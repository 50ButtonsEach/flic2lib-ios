# Flic Mic with flic2lib-ios

flic2lib-ios 1.9.0 adds support for the microphone on Flic Mic. This guide explains how the mic works, how to configure it, and gives code for the most common uses. The examples are in Swift. All the declarations, with their full documentation, are in `FLICButton.h`.

A complete app that uses everything below is available at [flic2lib-ios-mic-sample](https://github.com/50ButtonsEach/flic2lib-ios-mic-sample).

## How it works

- **The button records by itself.** You configure *rules* on the button. A rule says which button actions start a recording (*start triggers*), which actions stop it (*stop triggers*), and how to record. The button then starts and stops recordings without waiting for the app, so nothing is lost to Bluetooth latency.
- **A recording is a *stream*.** The app is told when a stream starts, receives its audio as Opus packets, and is told when it ends. The app can also start and stop a stream itself, for example for a live stream to the speaker.
- **Online and offline rules.** The button is *online* while it is connected to an app that has *attached* the mic, and *offline* otherwise. You configure two sets of rules: online rules for recordings started while online, and offline rules for recordings started while offline. The offline rules are stored on the button. The online rules are lost at every disconnect, so they're sent again at every connection.
- **Attaching.** Only one app at a time, per button, has the mic attached, and only that app receives audio. Attach is per connection, so configure the mic with `acceptStreams: true` every time the button becomes ready. If another app attaches the mic, `buttonDidDetachMic(_:)` is called.
- **Nothing is lost on a disconnect.** Audio stays in the button's buffer until the app has received it. The framework acknowledges received audio automatically. After a reconnect, or when the mic is attached again, the button replays every stream that wasn't fully delivered.
- **Recording starts when the trigger fires,** not when the button is pressed: at the press for Down, at the release for a click, after 1 second for a hold. For push-to-talk, start on Down so the first words aren't lost.
- **Every press is still a normal button event.** You get clicks and holds as usual next to the mic streams.

## Setup

Check `hasMic()`, and configure the mic each time the button becomes ready. A button that stayed connected while the app wasn't running is already ready when the app starts, and `buttonIsReady(_:)` is not called for it, so configure those buttons in `managerDidRestoreState(_:)`.

```swift
import flic2lib

final class FlicController: NSObject, FLICManagerDelegate, FLICButtonDelegate {

	override init() {
		super.init()
		FLICManager.configure(with: self, buttonDelegate: self, background: true)
	}

	func managerDidRestoreState(_ manager: FLICManager) {
		for button in manager.buttons() where button.isReady {
			configureMic(button)
		}
	}

	func buttonIsReady(_ button: FLICButton) {
		configureMic(button)
	}

	private func configureMic(_ button: FLICButton) {
		guard button.hasMic() == .yes else {
			return
		}
		// The same rules offline and online. See the examples below for the rules.
		button.configureMic(withOfflineRules: [pushToTalk(), longRecording()],
		                    onlineRules: nil,
		                    onlineSameAsOffline: true,
		                    acceptStreams: true) { result, hasOngoingHostStream, hostDefinedId, hasBufferedData in
			if result != .success {
				print("Configure mic failed: \(result.rawValue)")
			}
		}
	}

	// buttonDidConnect, didDisconnectWithError, didFailToConnectWithError and the
	// FLICManagerDelegate methods are also required.
}
```

- `onlineSameAsOffline: true` sends the rules once and uses them both offline and online. To use different rules, pass both arrays instead.
- `hasBufferedData` tells you that the button holds audio that hasn't been delivered yet. It is replayed right after this call.
- `hasOngoingHostStream` and `hostDefinedId` tell you about a recording the app started itself before, for example before the app was restarted.

## Receiving audio

```swift
func button(_ button: FLICButton, didStart stream: FLICButtonMicStream) {
	// A new stream, or a stream replayed after a reconnect. A replayed stream has the same
	// deviceDefinedId as before, so you can continue a recording you have partly received.
	// stream.trigger tells you which rule started it, for example .down or .doubleClickForSingleOrDoubleClick.
}

func button(_ button: FLICButton, didReceiveMicData opusPacket: Data, for stream: FLICButtonMicStream, position: UInt64, droppedAudio: UInt64) {
	// One Opus packet. Positions and lengths are in 2.5 ms units (FLICButtonMicSamplesPerUnit samples at 48 kHz).
}

func button(_ button: FLICButton, didEnd stream: FLICButtonMicStream) {
	// The whole stream has been received. stream.endReason says why it ended, and stream.totalLength how long it is.
}

func buttonDidDetachMic(_ button: FLICButton) {
	// Another app attached the mic. Call configureMic again to take it back.
}
```

If the connection is lost before `didEnd`, `didEnd` is not called for that stream object. The stream is announced again with a new object once the mic is attached again.

### Decoding

The audio is mono Opus ([RFC 6716](https://www.rfc-editor.org/rfc/rfc6716)) at 48 kHz, and the framework does not decode it. Use any Opus decoder, such as libopus through [swift-opus](https://github.com/alta/swift-opus). Follow these rules:

- **From the start of a stream** (the first packet has position 0): discard the first `stream.preSkip` decoded samples.
- **From the middle of a stream** (a replay after a reconnect, where the first packet has a non-zero `droppedAudio`): the button resends at least 80 ms before the part you haven't received. Decode those packets without packet loss concealment and discard the first 80 ms of output.
- **A gap** (a later packet with a non-zero `droppedAudio`): fill it with packet loss concealment.
- **Duplicates:** audio can arrive twice after a reconnect. Discard it by position.
- **Frame sizes vary:** don't assume a fixed frame size. `FLICButtonMicStream.opusPacketDuration(_:)` gives the duration of a packet.

`OpusStreamDecoder.swift` in the sample app implements all of these.

## Push-to-talk

Hold the button to record, release to stop.

```swift
func pushToTalk() -> FLICButtonMicRule {
	let rule = FLICButtonMicRule()
	rule.bigButtonStartTriggers = .down
	rule.bigButtonStopTriggers = .up
	return rule
}
```

Starting on Down means every click also records a very short stream. Ignore streams that are too short to be speech, for example shorter than half a second (`stream.totalLength < 200`).

## Long recording

Double-click to start, click to stop.

```swift
func longRecording() -> FLICButtonMicRule {
	let rule = FLICButtonMicRule()
	rule.bigButtonStartTriggers = .doubleClickForSingleOrDoubleClick
	rule.bigButtonStopTriggers = .singleClickForSingleOrDoubleClick
	// Stop by itself after 5 minutes (100 ms units), in case the user forgets to stop it.
	rule.maxDuration = 5 * 60 * 10
	// The user can't see that the button is recording: beep when it starts, and when the recording has been delivered.
	rule.buzzOnStart = sound(halftones: [0, 7])
	rule.buzzOnDelivery = sound(halftones: [7, 0])
	return rule
}
```

The double-click trigger fires at the second release, and the single-click trigger fires 0.5 seconds after a press that isn't followed by a second one. Both belong to the single click / double click detection mode, which has to wait to rule out a double click. If you only need clicks and holds, triggers from the click / hold mode, such as `.clickForClickOrHold`, fire faster.

### Push-to-talk and long recording together

Configure both rules. The presses of the double-click start push-to-talk streams, so let the long recording replace them:

```swift
// In longRecording(): a double-click ends the push-to-talk stream it started, and the long recording begins.
rule.triggerConflictPreempt = true

// In pushToTalk(): the click that stops a long recording must not interrupt it.
rule.triggerConflictPreempt = false
```

`triggerConflictPreempt` applies when a rule's start trigger fires while another stream is recording. `true` ends the current stream and starts the new one. `false` keeps the current stream and the new start fails.

## Live stream started by the app

The app can start a stream itself, for example to play the mic on the phone's speaker. No rule is needed.

```swift
let liveId = UInt64.random(in: 1 ... .max) // Random, so it can't match a stream already on the button

func startLiveStream(_ button: FLICButton) {
	let params = FLICButtonMicStreamParams()
	params.lowLatency = true           // Send each frame as soon as it's ready
	params.maxQueueLength = 5          // Keep at most 500 ms on the button if the link is slow
	params.micOffTimeout = 0           // Stop recording at a disconnect...
	params.bufferRetentionTimeout = 0  // ...and discard what wasn't delivered
	button.startMicStream(withHostDefinedId: liveId, params: params) { result in
		// On .success, button(_:didStart:) follows with stream.originHost == true.
	}
}

func stopLiveStream(_ button: FLICButton) {
	button.stopMicStream(withHostDefinedId: liveId, discard: true) { result in }
}
```

Starting a stream from the app ends any stream that is recording. Use `stopMicStream(withDeviceDefinedId:discard:completionHandler:)` to stop a stream that a rule started.

## Recording while disconnected

The offline rules decide what the button records while it isn't connected to your app. Recordings are delivered at the next connection, in the order they were recorded. `stream.recordedOffline` tells you which streams were recorded offline.

**Buffer.** The button has one shared buffer of about 96 KB for all streams that haven't been delivered. At the default 16 kbit/s that is about 48 seconds of audio in total:

| Bitrate | About |
| --- | --- |
| 32 kbit/s | 24 s |
| 16 kbit/s (default) | 48 s |
| 12 kbit/s | 64 s |
| 6 kbit/s | 128 s |

Lower the bitrate for offline recording to fit more:

```swift
rule.bitrateOfflineKbps = 8      // 6-32 kbit/s, used for recordings started offline
rule.adaptiveBitrate = true      // Switch to 6 kbit/s when the buffer is more than about 25% full
```

**When the buffer is full**, `overflowStop` decides what happens:
- `false` (default): the oldest audio is dropped to make room, and the recording continues. The app sees the dropped part as `droppedAudio`.
- `true`: the recording stops, with end reason `.bufferFull`.

`buzzOnBufferFull` plays in either case. `maxQueueLength` (in 100 ms units) limits how much of a single stream is kept: once a stream reaches it, the stream's own oldest audio is dropped.

**Timeouts:**
- `micOffTimeout`: how long after a disconnect the button keeps recording. The default is infinite, so a recording continues until a stop trigger or `maxDuration`.
- `bufferRetentionTimeout`: how long an undelivered recording is kept before it is discarded. The default is infinite.

Both are given in seconds and rounded up to a value the button can store: 1-second steps up to 2 minutes, then minutes, hours, days and weeks, up to 44 weeks. Use `FLICButtonMicTimeoutInfinite` for no limit.

**Keep in mind:**
- The buffer is in RAM: a reboot or a battery change loses every recording that hasn't been delivered. The offline rules are kept.
- An empty offline rule list (`withOfflineRules: []`) disables recording while offline.
- `failOfflineStart = true` makes a rule never start a recording while offline. Combine it with `buzzOnOfflineStart` to tell the user that the button isn't connected.

## Buzzer sounds

A rule can play a sound at these moments:

| Property | Plays |
| --- | --- |
| `buzzOnStart` | When the recording starts |
| `buzzOnOfflineStart` | Instead of `buzzOnStart`, when a start is attempted while offline (also if `failOfflineStart` stops it) |
| `buzzOnDelivery` | When the whole recording has been delivered to the app and acknowledged |
| `buzzOnBufferFull` | When the buffer becomes full, or when a recording stops or can't start because of it |

A sound is up to 30 notes. Each note has a tone and a duration, and all notes in a sound share one duration unit, from 1 ms to 160 ms:

```swift
/// Short beeps in octave 7, one per halftone above C (0 = C, 7 = G).
func sound(halftones: [UInt]) -> FLICButtonMicBuzzerSound? {
	let notes = halftones.map {
		FLICButtonMicBuzzerNote(tone: FLICButtonMicBuzzerNote.tone(withOctave: 7, halftonesAboveC: $0),
		                        duration: 8) // 8 × 10 ms = 80 ms
	}
	return FLICButtonMicBuzzerSound(durationUnit: .unit10ms, notes: notes)
}
```

- A tone is 0 for C0, plus one per halftone. `FLICButtonMicBuzzerToneSilence` is a pause.
- The button copies a stream's sounds when the stream starts, so changing the rules later doesn't change the sounds of a recording that is waiting for delivery.
- `stream.hasBuzzOnStart`, `hasBuzzOnDelivery` etc. tell you which sounds a received stream has.

## Limits

- **Rules per button.** The whole configuration must fit in one 128-byte packet: each rule takes 17 bytes and each distinct sound 1 + 2 × notes bytes, up to 120 bytes in total. That is at most 7 rules, fewer with sounds. Identical sounds are sent only once. If the offline and online rules don't fit together, configure them in two calls: one with `onlineRules: nil` and one with `offlineRules: nil`.
- **One rule per trigger.** A start trigger can be used by only one rule per button in each rule set.
- **Same trigger to start and stop.** If a trigger is both, it stops the recording; using the same trigger for both gives a toggle.
- **One recording at a time.** Finished recordings can wait in the buffer while a new one records.
- **Pairing.** While any mic rule is configured, the button enters pairing mode only when both buttons are held for 7 seconds, so that a long push-to-talk doesn't start pairing.
