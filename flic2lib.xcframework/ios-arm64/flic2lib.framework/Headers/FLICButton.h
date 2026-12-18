//
//  FLICButton.h
//  flic2lib
//
//  Created by Anton Meier on 2019-04-11.
//  Copyright © 2020 Shortcut Labs. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <flic2lib/FLICEnums.h>

NS_ASSUME_NONNULL_BEGIN

@class FLICButtonEvent, FLICDuoPushTwistNotificationButtonInfo;

typedef NS_ENUM(NSInteger, FLICButtonFallDetectionState) {
    FLICButtonFallDetectionStateTriggered,
    FLICButtonFallDetectionStatePreFallDataCollected,
    FLICButtonFallDetectionStateCompleted,
    FLICButtonFallDetectionStateDisabled,
};

typedef NS_ENUM(NSInteger, FLICButtonEnableAccelerometerStreamingResult) {
    FLICButtonEnableAccelerometerStreamingResultSuccess = 0,
    FLICButtonEnableAccelerometerStreamingResultInvalidConfig,
    FLICButtonEnableAccelerometerStreamingResultBusy,
    FLICButtonEnableAccelerometerStreamingResultNotReady,
    FLICButtonEnableAccelerometerStreamingResultNotSupported,
    FLICButtonEnableAccelerometerStreamingResultFirmwareUpdateNeeded,
};

typedef NS_ENUM(NSInteger, FLICButtonEnableFallDetectionResult) {
    FLICButtonEnableFallDetectionResultSuccess = 0,
    FLICButtonEnableFallDetectionResultInvalidConfig,
    FLICButtonEnableFallDetectionResultBusy,
    FLICButtonEnableFallDetectionResultNotReady,
    FLICButtonEnableFallDetectionResultNotSupported,
    FLICButtonEnableFallDetectionResultFirmwareUpdateNeeded,
};

typedef NS_ENUM(NSInteger, FLICButtonSetAlwaysReconnectResult) {
    FLICButtonSetAlwaysReconnectResultSuccess = 0,
    FLICButtonSetAlwaysReconnectResultNotConnected,
    FLICButtonSetAlwaysReconnectResultNotSupported,
    FLICButtonSetAlwaysReconnectResultFirmwareUpdateNeeded,
};

typedef NS_ENUM(uint8_t, FLICButtonAccelerometerFullScaleSelection) {
    FLICButtonAccelerometerFullScaleSelectionTwoG = 0,
    FLICButtonAccelerometerFullScaleSelectionFourG = 1,
    FLICButtonAccelerometerFullScaleSelectionEightG = 2,
    FLICButtonAccelerometerFullScaleSelectionSixteenG = 3,
};

@interface FLICButtonAccelerometerDataPoint : NSObject

@property (nonatomic, readonly) float x;
@property (nonatomic, readonly) float y;
@property (nonatomic, readonly) float z;

@end

@interface FLICButtonAccelerometerData : NSObject

@property (nonatomic, readonly, copy) NSArray<FLICButtonAccelerometerDataPoint *> *points;

@end

@interface FLICButtonFallDetectionEvent : NSObject

@property (nonatomic, readonly) FLICButtonFallDetectionState state;
@property (nonatomic, readonly) uint16_t preFallSampleRate;
@property (nonatomic, readonly) uint16_t preFallExpectedSampleCount;
@property (nonatomic, readonly, strong) FLICButtonAccelerometerData *preFallAccelerometerData;
@property (nonatomic, readonly) uint16_t postFallSampleRate;
@property (nonatomic, readonly) uint16_t postFallExpectedSampleCount;
@property (nonatomic, readonly, strong) FLICButtonAccelerometerData *postFallAccelerometerData;

@end

@interface FLICButtonAccelerometerStreamingConfig : NSObject

@property (nonatomic, readonly) uint8_t lowPowerMode;
@property (nonatomic, readonly) uint8_t mode;
@property (nonatomic, readonly) uint8_t outputDataRate;
@property (nonatomic, readonly) uint8_t bandwidthFilter;
@property (nonatomic, readonly) FLICButtonAccelerometerFullScaleSelection fullScaleSelection;
@property (nonatomic, readonly) uint8_t filterDatatypeSelection;
@property (nonatomic, readonly) uint8_t lowNoise;
@property (nonatomic, readonly) uint8_t highPassRefMode;
@property (nonatomic, readonly) uint8_t onlyWhilePressed;
@property (nonatomic, readonly) uint8_t samplesPerBurst;

- (instancetype)initWithLowPowerMode:(uint8_t)lowPowerMode
                                mode:(uint8_t)mode
                      outputDataRate:(uint8_t)outputDataRate
                     bandwidthFilter:(uint8_t)bandwidthFilter
                  fullScaleSelection:(FLICButtonAccelerometerFullScaleSelection)fullScaleSelection
             filterDatatypeSelection:(uint8_t)filterDatatypeSelection
                            lowNoise:(uint8_t)lowNoise
                     highPassRefMode:(uint8_t)highPassRefMode
                    onlyWhilePressed:(uint8_t)onlyWhilePressed
                     samplesPerBurst:(uint8_t)samplesPerBurst;

@end

@interface FLICButtonBuzzerNote : NSObject

/// The note pitch in hz
@property (nonatomic, readonly) float hz;
/// The note duration in milliseconds, from 0 to 65535.
@property (nonatomic, readonly) uint16_t duration;

/// The note pitch in hz, 0 indicates silence
/// The note duration in milliseconds, from 0 to 65535.
- (instancetype)initWithHz:(float)hz duration:(uint16_t)duration;

@end

@interface FLICButtonFallDetectionConfig : NSObject

/// The acceleration magnitude threshold, in mg, used to enter the low-G state.
/// The average acceleration magnitude must remain below this threshold for at least lowGDurationMs before the device starts listening for an impact.
@property (nonatomic, readonly) uint16_t lowGThresholdMg;

/// The minimum duration, in milliseconds, that the average acceleration magnitude must remain below lowGThresholdMg to enter the low-G state.
@property (nonatomic, readonly) uint16_t lowGDurationMs;

/// The maximum time, in milliseconds, allowed between entering the low-G state and detecting the high-G impact event.
/// This allows a short transition window between the falling phase and the impact, so falls can still be detected when the impact is delayed or less abrupt.
/// Increasing this value can also increase the probability of false positives.
/// If no matching high-G event is detected within this timeout, the fall detection sequence is not considered a fall.
@property (nonatomic, readonly) uint16_t highGTimeoutMs;

/// The acceleration magnitude threshold, in mg, used to detect the impact after the low-G state has been entered.
@property (nonatomic, readonly) uint16_t highGThresholdMg;

/// The high-G smoothing window, in milliseconds, used when evaluating the impact threshold.
/// The acceleration magnitude must remain at or above highGThresholdMg for this window, which filters out short spikes while still accepting impact-like thuds.
@property (nonatomic, readonly) uint16_t highGTimeWindowMs;

/// The duration, in milliseconds, that accelerometer samples are recorded after a fall has been detected.
/// When a high-G event is detected within highGTimeoutMs, the device sends a fall detection triggered event and continues recording for this duration before streaming the post-event data to the host.
@property (nonatomic, readonly) uint16_t postEventRecordDurationMs;

/// The accelerometer full-scale range selection used while fall detection is active.
@property (nonatomic, readonly) FLICButtonAccelerometerFullScaleSelection fullScaleSelection;

- (instancetype)initWithLowGThresholdMg:(uint16_t)lowGThresholdMg
                         lowGDurationMs:(uint16_t)lowGDurationMs
                         highGTimeoutMs:(uint16_t)highGTimeoutMs
                       highGThresholdMg:(uint16_t)highGThresholdMg
                      highGTimeWindowMs:(uint16_t)highGTimeWindowMs
              postEventRecordDurationMs:(uint16_t)postEventRecordDurationMs
                     fullScaleSelection:(FLICButtonAccelerometerFullScaleSelection)fullScaleSelection;

@end

/// Button actions that start or stop a mic stream.
///
/// Start and stop triggers are sets of these values, combined with bitwise OR. A trigger reported by a stream has
/// exactly one bit set.
///
/// Each trigger belongs to a detection mode. A mode decides how a press is classified, and so when its triggers fire:
/// modes that must tell more actions apart have to wait longer before they can decide. Pick the mode with the fewest
/// actions you need, to start or stop with the least delay. Triggers from different modes can be combined, for
/// example a start trigger from one mode and a stop trigger from another.
///
/// Examples: push-to-talk starts on Down and stops on Up. A toggled memo starts and stops on ClickForClickOrHold.
/// Hold-to-talk starts on HoldForClickOrHold and stops on Up.
typedef NS_OPTIONS(NSUInteger, FLICButtonMicTrigger) {
    /// Fires as soon as the button is pressed.
    FLICButtonMicTriggerDown = 1 << 0,
    /// Fires as soon as the button is released.
    FLICButtonMicTriggerUp = 1 << 1,
    /// Fires on release, if the button was released within 1 second. Does not wait to rule out a double click.
    FLICButtonMicTriggerClickForClickOrHold = 1 << 2,
    /// Fires while the button is still pressed, once it has been held for 1 second.
    FLICButtonMicTriggerHoldForClickOrHold = 1 << 3,
    /// Fires when a press is not followed by a second press within 0.5 seconds of the first: 0.5 seconds after the
    /// press, or at release if that is later. A long press also counts as a single click.
    FLICButtonMicTriggerSingleClickForSingleOrDoubleClick = 1 << 4,
    /// Fires at the second release, when the two presses started less than 0.5 seconds apart.
    FLICButtonMicTriggerDoubleClickForSingleOrDoubleClick = 1 << 5,
    /// Like SingleClickForSingleOrDoubleClick, except that a press held for 1 second is a hold, not a single click.
    FLICButtonMicTriggerSingleClickForSingleOrDoubleClickOrHold = 1 << 6,
    /// Fires at the second release, when the two presses started less than 0.5 seconds apart, even if the second
    /// press was held for 1 second.
    FLICButtonMicTriggerDoubleClickForSingleOrDoubleClickOrHold = 1 << 7,
    /// Fires while the button is still pressed, once it has been held for 1 second, unless the press is the second
    /// press of a double click.
    FLICButtonMicTriggerHoldForSingleOrDoubleClickOrHold = 1 << 8,
    /// Fires when the button's gesture recognition detects a swipe to the left.
    FLICButtonMicTriggerSwipeLeft = 1 << 9,
    /// Fires when the button's gesture recognition detects a swipe to the right.
    FLICButtonMicTriggerSwipeRight = 1 << 10,
    /// Fires when the button's gesture recognition detects a swipe up.
    FLICButtonMicTriggerSwipeUp = 1 << 11,
    /// Fires when the button's gesture recognition detects a swipe down.
    FLICButtonMicTriggerSwipeDown = 1 << 12,
};

/// The reason a mic stream ended.
typedef NS_ENUM(NSInteger, FLICButtonMicStreamEndReason) {
    /// One of the stop triggers fired. The trigger and button are reported in the stream.
    FLICButtonMicStreamEndReasonStopTrigger = 0,
    /// Stopped by a host, with stopMicStreamWithHostDefinedId:discard:completionHandler: or
    /// stopMicStreamWithDeviceDefinedId:discard:completionHandler: from this or any other app.
    FLICButtonMicStreamEndReasonHostStop = 1,
    /// The stream recorded for its max duration.
    FLICButtonMicStreamEndReasonMaxDuration = 2,
    /// A host started a new stream, with startMicStreamWithHostDefinedId:params:completionHandler: from this or any other app.
    FLICButtonMicStreamEndReasonPreemptedByHost = 3,
    /// The global buffer filled and the stream's overflowStop is set.
    FLICButtonMicStreamEndReasonBufferFull = 4,
    /// Another rule's start trigger fired with triggerConflictPreempt set. The trigger and button are reported in the stream.
    FLICButtonMicStreamEndReasonPreemptedByTrigger = 5,
    /// The mic-off timeout expired after a disconnect.
    FLICButtonMicStreamEndReasonMicOffTimeout = 6,
};

/// The duration unit of the notes in a FLICButtonMicBuzzerSound.
typedef NS_ENUM(NSInteger, FLICButtonMicBuzzerDurationUnit) {
    FLICButtonMicBuzzerDurationUnit1ms = 0,
    FLICButtonMicBuzzerDurationUnit2ms = 1,
    FLICButtonMicBuzzerDurationUnit5ms = 2,
    FLICButtonMicBuzzerDurationUnit10ms = 3,
    FLICButtonMicBuzzerDurationUnit20ms = 4,
    FLICButtonMicBuzzerDurationUnit40ms = 5,
    FLICButtonMicBuzzerDurationUnit80ms = 6,
    FLICButtonMicBuzzerDurationUnit160ms = 7,
};

/// Whether a button has a mic.
typedef NS_ENUM(NSInteger, FLICButtonHasMic) {
    /// Not known yet: the button was paired with a library version that didn't know about the mic, and has not been
    /// verified with this library version since.
    FLICButtonHasMicUnknown = 0,
    /// The button doesn't have a mic.
    FLICButtonHasMicNo,
    /// The button has a mic.
    FLICButtonHasMicYes,
};

typedef NS_ENUM(NSInteger, FLICButtonConfigureMicResult) {
    /// The configuration was applied.
    FLICButtonConfigureMicResultSuccess = 0,
    /// The button rejected the configuration. Nothing changed.
    FLICButtonConfigureMicResultInvalidConfig,
    /// The button is busy. Nothing changed.
    FLICButtonConfigureMicResultBusy,
    /// The button is not connected and ready (see buttonIsReady:). Nothing was sent.
    FLICButtonConfigureMicResultNotReady,
    /// The button doesn't have a mic. Nothing was sent.
    FLICButtonConfigureMicResultNotSupported,
    /// The arguments are out of range, contradict each other, use a start trigger for the same button in more than one
    /// rule of the same rule map, have more than 15 distinct buzzer sounds, or don't fit in one packet. Nothing was sent.
    FLICButtonConfigureMicResultInvalidArguments,
};

typedef NS_ENUM(NSInteger, FLICButtonStartMicStreamResult) {
    /// The stream was started. button:didStartMicStream: follows.
    FLICButtonStartMicStreamResultSuccess = 0,
    /// The button rejected the stream parameters. Nothing is preempted.
    FLICButtonStartMicStreamResultInvalidParameters,
    /// Not enough room in the button's buffer to start the stream. Nothing is preempted.
    FLICButtonStartMicStreamResultBufferFull,
    /// The button is not connected and ready (see buttonIsReady:). Nothing was sent.
    FLICButtonStartMicStreamResultNotReady,
    /// The button doesn't have a mic. Nothing was sent.
    FLICButtonStartMicStreamResultNotSupported,
    /// The parameters are out of range or don't fit in one packet. Nothing was sent.
    FLICButtonStartMicStreamResultInvalidArguments,
};

typedef NS_ENUM(NSInteger, FLICButtonStopMicStreamResult) {
    /// The stream was stopped.
    FLICButtonStopMicStreamResultSuccess = 0,
    /// No stream with that ID, or (without discard) the stream had already finished recording.
    FLICButtonStopMicStreamResultUnknownIdOrAlreadyFinished,
    /// The button is not connected and ready (see buttonIsReady:). Nothing was sent.
    FLICButtonStopMicStreamResultNotReady,
    /// The button doesn't have a mic. Nothing was sent.
    FLICButtonStopMicStreamResultNotSupported,
};

typedef NS_ENUM(NSInteger, FLICButtonDiscardMicStreamsResult) {
    /// The buffer was discarded. Every mic event from now on belongs to a stream started after the button received the
    /// request, except an ongoing recording if it was kept.
    FLICButtonDiscardMicStreamsResultSuccess = 0,
    /// The button is not connected and ready (see buttonIsReady:). Nothing was sent.
    FLICButtonDiscardMicStreamsResultNotReady,
    /// The button doesn't have a mic. Nothing was sent.
    FLICButtonDiscardMicStreamsResultNotSupported,
};

typedef NS_ENUM(NSInteger, FLICButtonGetMicOfflineConfigResult) {
    /// The offline rules were read.
    FLICButtonGetMicOfflineConfigResultSuccess = 0,
    /// The button is not connected and ready (see buttonIsReady:). Nothing was sent.
    FLICButtonGetMicOfflineConfigResultNotReady,
    /// The button doesn't have a mic. Nothing was sent.
    FLICButtonGetMicOfflineConfigResultNotSupported,
    /// The response from the button could not be parsed.
    FLICButtonGetMicOfflineConfigResultInvalidResponse,
};

/// The number of 48 kHz samples per 2.5 ms unit. Positions and lengths of mic audio are given in 2.5 ms units.
static const NSUInteger FLICButtonMicSamplesPerUnit = 120;
/// Timeout meaning infinite, for micOffTimeout and bufferRetentionTimeout.
static const NSTimeInterval FLICButtonMicTimeoutInfinite = -1;
/// The longest finite timeout for micOffTimeout and bufferRetentionTimeout, 44 weeks in seconds.
static const NSTimeInterval FLICButtonMicMaxFiniteTimeout = 44 * 7 * 24 * 3600;
/// Tone meaning silence for the note's duration.
static const uint8_t FLICButtonMicBuzzerToneSilence = 255;
/// The maximum number of notes in a buzzer sound.
static const NSUInteger FLICButtonMicBuzzerSoundMaxNotes = 30;

/// A note in a FLICButtonMicBuzzerSound.
@interface FLICButtonMicBuzzerNote : NSObject

/// The tone, where 0 is C0 and every increment is one halftone. FLICButtonMicBuzzerToneSilence = silence.
@property (nonatomic, readonly) uint8_t tone;
/// The duration, in units of the sound's duration unit.
@property (nonatomic, readonly) uint8_t duration;

/// - Parameter tone: 0-255, where 0 = C0 and +1 per halftone, FLICButtonMicBuzzerToneSilence = silence.
///   See toneWithOctave:halftonesAboveC:.
/// - Parameter duration: 0-255, in units of the sound's duration unit.
- (instancetype)initWithTone:(uint8_t)tone duration:(uint8_t)duration;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/// - Parameter octave: The octave, where 0 is the octave starting with C0 (0-21).
/// - Parameter halftonesAboveC: 0 = C, 1 = C#, ..., 9 = A, 11 = B.
+ (uint8_t)toneWithOctave:(NSUInteger)octave halftonesAboveC:(NSUInteger)halftonesAboveC;

@end

/// A buzzer sound played by the mic feature, for example when a stream starts.
///
/// A sound consists of up to 30 notes, whose durations share the sound's duration unit.
/// Equal sounds are merged when sent to the button, so the same sound can be used by several rules without wasting packet space.
@interface FLICButtonMicBuzzerSound : NSObject <NSCopying>

@property (nonatomic, readonly) FLICButtonMicBuzzerDurationUnit durationUnit;
/// The duration unit in milliseconds.
@property (nonatomic, readonly) NSUInteger durationUnitMs;
@property (nonatomic, readonly) NSArray<FLICButtonMicBuzzerNote *> *notes;

/// - Parameter durationUnit: The unit of the note durations.
/// - Parameter notes: The notes, at most 30.
/// - Returns: nil if there are more than 30 notes or durationUnit is out of range.
- (nullable instancetype)initWithDurationUnit:(FLICButtonMicBuzzerDurationUnit)durationUnit
                                        notes:(NSArray<FLICButtonMicBuzzerNote *> *)notes;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

@end

/// The parameters of a mic stream.
///
/// Used directly in startMicStreamWithHostDefinedId:params:completionHandler: and as the base of FLICButtonMicRule, which adds start triggers.
/// Start and stop triggers are sets of FLICButtonMicTrigger values, combined with bitwise OR.
/// The big and small buttons are the two buttons of a Flic Duo.
@interface FLICButtonMicStreamParams : NSObject <NSCopying>

/// Stop triggers for the big button. With no stop triggers on either button, only the host, max duration or another end condition stops the stream.
/// The same trigger as the start trigger gives a toggle.
@property (nonatomic) FLICButtonMicTrigger bigButtonStopTriggers;
/// Stop triggers for the small button.
@property (nonatomic) FLICButtonMicTrigger smallButtonStopTriggers;
/// The bitrate in kbit/s, 6-32, while online. Default 16.
@property (nonatomic) uint8_t bitrateOnlineKbps;
/// The bitrate in kbit/s, 6-32, while offline. Default 16.
@property (nonatomic) uint8_t bitrateOfflineKbps;
/// The max queue length in 100 ms units, 0-2047, where 0 = the whole buffer. When reached, this stream's oldest frames are dropped as new ones are inserted.
@property (nonatomic) uint16_t maxQueueLength;
/// The max duration in 100 ms units, 0 = no limit.
@property (nonatomic) uint16_t maxDuration;
/// The behaviour when the global buffer is full. NO = drop the oldest audio, YES = stop the stream (end reason buffer full),
/// or fail to start if the buffer can't hold a minimal stream.
@property (nonatomic) BOOL overflowStop;
/// Encode at 6 kbit/s when the buffered audio exceeds about 25% of the global buffer.
@property (nonatomic) BOOL adaptiveBitrate;
/// Send frames as soon as one is ready rather than accumulating them.
@property (nonatomic) BOOL lowLatency;
/// A start attempted while offline always fails. buzzOnOfflineStart still plays if set.
/// Unused for host-started streams, but echoed back in the stream's params.
@property (nonatomic) BOOL failOfflineStart;
/// Played when a start is attempted while offline, whether or not the stream starts (except when it fails because of a
/// trigger conflict). When set, buzzOnStart is not used for offline starts. Unused for host-started streams. nil = disabled.
@property (nonatomic, copy, nullable) FLICButtonMicBuzzerSound *buzzOnOfflineStart;
/// Played when the start trigger is confirmed and the stream starts. nil = disabled.
@property (nonatomic, copy, nullable) FLICButtonMicBuzzerSound *buzzOnStart;
/// Played when the whole stream has been delivered and acknowledged. nil = disabled.
@property (nonatomic, copy, nullable) FLICButtonMicBuzzerSound *buzzOnDelivery;
/// Played when the global buffer becomes full (overflowStop NO), or when the stream stops or fails to start because of it (overflowStop YES). nil = disabled.
@property (nonatomic, copy, nullable) FLICButtonMicBuzzerSound *buzzOnBufferFull;
/// The time in seconds after a disconnect before the mic stops (end reason FLICButtonMicStreamEndReasonMicOffTimeout), or
/// FLICButtonMicTimeoutInfinite. The timer starts at every disconnect of a logical connection that had the mic attached. If the recording
/// was started offline, the timer also starts at record start, unless the timeout is 0 (immediately).
///
/// The button can only represent certain values, so the time is rounded up to the nearest representable value, and reading the
/// property gives the value that will be used. See bufferRetentionTimeout for the representable values. A negative value, or a
/// value above FLICButtonMicMaxFiniteTimeout, gives FLICButtonMicTimeoutInfinite. Default FLICButtonMicTimeoutInfinite.
@property (nonatomic) NSTimeInterval micOffTimeout;
/// The time in seconds an undelivered recording is kept before it is discarded, or FLICButtonMicTimeoutInfinite. The timer starts
/// at the same time as for micOffTimeout. It only runs while the mic is detached: when an app attaches the mic again, the timer
/// is stopped and cleared.
///
/// Rounded up like micOffTimeout. The representable values are:
/// - 0-120 seconds, in 1 second steps (0 = immediately)
/// - 3-60 minutes, in 1 minute steps
/// - 62-120 minutes, in 2 minute steps
/// - 3-24 hours, in 1 hour steps
/// - 2-14 days, in 1 day steps
/// - 4-44 weeks, in 4 week steps (44 weeks = FLICButtonMicMaxFiniteTimeout)
/// - infinite (FLICButtonMicTimeoutInfinite)
///
/// Default FLICButtonMicTimeoutInfinite.
@property (nonatomic) NSTimeInterval bufferRetentionTimeout;
/// YES = preempt an ongoing stream when this rule's start trigger fires, NO = fail the new start.
@property (nonatomic) BOOL triggerConflictPreempt;

@end

/// A mic rule, used in configureMicWithOfflineRules:onlineRules:onlineSameAsOffline:acceptStreams:completionHandler:.
///
/// A rule consists of start triggers plus the stream parameters. For a particular button, a start trigger may be set
/// in only one rule of the offline rules, and in only one rule of the online rules.
@interface FLICButtonMicRule : FLICButtonMicStreamParams

/// Start triggers for the big button.
@property (nonatomic) FLICButtonMicTrigger bigButtonStartTriggers;
/// Start triggers for the small button.
@property (nonatomic) FLICButtonMicTrigger smallButtonStartTriggers;

@end

/// A mic stream, as announced by button:didStartMicStream:.
///
/// A new object is created each time the button announces the stream, so the same stream (e.g. one that was not fully
/// delivered before a disconnect) can be represented by several objects over time. Use deviceDefinedId to recognize it.
///
/// Positions and lengths are in 2.5 ms units (FLICButtonMicSamplesPerUnit samples at 48 kHz).
/// The framework acknowledges received audio automatically, about every 500 ms and at the end of the stream.
/// Opus decoding is left to the app.
@interface FLICButtonMicStream : NSObject

/// The 13-bit short ID, assigned by counting the announced streams on the current logical connection. Only unique within
/// the connection, e.g. useful for logging.
@property (nonatomic, readonly) uint16_t shortId;
/// The host-defined ID set in startMicStreamWithHostDefinedId:params:completionHandler:. Only valid if originHost.
@property (nonatomic, readonly) uint64_t hostDefinedId;
/// The device-defined ID, chosen by the button. A stream replayed after a reconnect has the same value, so it can be matched
/// with one partly received earlier. Also used to stop the stream with stopMicStreamWithDeviceDefinedId:discard:completionHandler:.
@property (nonatomic, readonly) uint64_t deviceDefinedId;
/// When the start trigger was confirmed (or the button handled the start request), in ms since the button booted.
@property (nonatomic, readonly) uint64_t triggerTimestamp;
/// YES if started by startMicStreamWithHostDefinedId:params:completionHandler:, NO if started by a button trigger.
@property (nonatomic, readonly) BOOL originHost;
/// The button (0 = big, 1 = small) whose trigger started the stream. Only valid if not originHost.
@property (nonatomic, readonly) uint8_t button;
/// The trigger that started the stream (one bit set). Only valid if not originHost.
@property (nonatomic, readonly) FLICButtonMicTrigger trigger;
/// The stream was started while offline (see configureMicWithOfflineRules:onlineRules:onlineSameAsOffline:acceptStreams:completionHandler:),
/// using the offline rules.
@property (nonatomic, readonly) BOOL recordedOffline;
/// The stream started before this app attached the mic on the current connection.
@property (nonatomic, readonly) BOOL startedBeforeAttach;
/// The length (2.5 ms units, dropped audio included) stored when the stream was announced.
@property (nonatomic, readonly) uint64_t recordedSoFar;
/// The recording had already ended when the stream was announced.
@property (nonatomic, readonly) BOOL recordingCompleted;
/// The Opus pre-skip in samples at 48 kHz. Discard this many output samples when decoding from the start of the stream.
@property (nonatomic, readonly) uint16_t preSkip;
/// The stream parameters in effect. The buzzer sounds are always nil; use hasBuzzOnStart etc.
@property (nonatomic, readonly, strong) FLICButtonMicStreamParams *params;
/// Whether buzzOnOfflineStart is set for the stream.
@property (nonatomic, readonly) BOOL hasBuzzOnOfflineStart;
/// Whether buzzOnStart is set for the stream.
@property (nonatomic, readonly) BOOL hasBuzzOnStart;
/// Whether buzzOnDelivery is set for the stream.
@property (nonatomic, readonly) BOOL hasBuzzOnDelivery;
/// Whether buzzOnBufferFull is set for the stream.
@property (nonatomic, readonly) BOOL hasBuzzOnBufferFull;

/// The position (2.5 ms units, dropped audio included) up to which audio has been received on this connection.
@property (nonatomic, readonly) uint64_t receivedSoFar;

/// YES once the stream has ended (already YES when button:didEndMicStream: is called). The properties below are only valid then.
@property (nonatomic, readonly) BOOL ended;
/// When the stream ended, in ms since the button booted.
@property (nonatomic, readonly) uint64_t stopTimestamp;
/// The total length recorded (2.5 ms units), dropped audio included.
@property (nonatomic, readonly) uint64_t totalLength;
@property (nonatomic, readonly) FLICButtonMicStreamEndReason endReason;
/// The stopping or preempting trigger (one bit set). Only valid for FLICButtonMicStreamEndReasonStopTrigger and FLICButtonMicStreamEndReasonPreemptedByTrigger.
@property (nonatomic, readonly) FLICButtonMicTrigger stopTrigger;
/// The button (0 = big, 1 = small) of the stopping or preempting trigger. Only valid for FLICButtonMicStreamEndReasonStopTrigger and FLICButtonMicStreamEndReasonPreemptedByTrigger.
@property (nonatomic, readonly) uint8_t stopButton;

- (instancetype)init NS_UNAVAILABLE;
+ (instancetype)new NS_UNAVAILABLE;

/// Calculates the duration of an Opus packet (RFC 6716 section 3) from its TOC byte and frame count.
/// - Returns: The duration in 2.5 ms units, or -1 if the packet is malformed.
+ (NSInteger)opusPacketDuration:(NSData *)packet;

@end

@protocol FLICButtonDelegate;

/// An instance of this class represents a physical Flic.
@interface FLICButton : NSObject

/// This identifier is guaranteed to be the same for each Flic paired to a particular iOS device. Thus it can be used to identify a Flic within an app.
/// However, If you need to identify Flics cross different apps on different iOS devices, then you should have look at the either uuid, serialNumber, or bluetoothAddress.
@property(readonly, nonatomic, strong, nonnull) NSUUID *identifier;

/// The delegate that will receive events related to this particular Flic.
/// You can either set this delegate manually for each button, or let the manager do so automatically using the buttonDelegate as default.
@property(weak, nonatomic, nullable) id<FLICButtonDelegate> delegate;

/// The bluetooth advertisement name of the Flic. This will be the same name that is shown by iOS it its bluetooth settings.
@property(nonatomic, readonly, strong, nullable) NSString *name;

/// With this property you can read out the display name that the user may change in for example the Flic app. This value can also be changed from third party apps
/// integrating this framework (including your app). The purpose of this is to provide more human readable name that the user can use to identify its Flic's across apps.
/// For example "Kitchen Flic" or "Bedroom Lights". The nickname has a maximum length limit of 23 bytes. Keep in mind that this is the length in bytes, and not the
/// number of UTF8 characters (which may be up to 4 bytes long). If you write anything longer than 23 bytes then the nickname will automatically be truncated to at
/// most 23 bytes. When truncating the string, the framework will always cut between UTF8 character, so you don't have to worry about writing half an emoji, for example.
@property(nonatomic, readwrite, strong, nullable) NSString *nickname;

/// The bluetooth address of the Flic. This will be a string representation of a 49 bit long address. Example: "00:80:e4:da:12:34:56"
@property(nonatomic, readonly, strong, nonnull) NSString *bluetoothAddress;

/// This is a unique identifier string that best used to identify a Flic. This is for example used to identify Flics on all our API endpoints.
@property(nonatomic, readonly, strong, nonnull) NSString *uuid;

/// The serial number is a production identifier that is printed on the backside of the Flic inside the battery hatch.
/// This serves no other purpose than allowing a user to identify a button by manually looking at it. Can be useful in some cases.
@property(nonatomic, readonly, strong, nonnull) NSString *serialNumber;

/// Returns YES if this button is a Flic Duo
- (BOOL)isFlicDuo;

/// Use this property to let the flic2lib know what type of click events you are interested it. By default you will get Click, Double Click and Hold events.
/// However, if you for example are only interested in Click events then you can set this property to FLICButtonTriggerModeClick. Doing so will allow the flic2lib to
/// deliver the events quicker since it can now ignore Double Click and Hold.
@property(nonatomic, readwrite) FLICButtonTriggerMode triggerMode;

/// Lets you know if the Flic is Connected, Disconnected, Connecting, or Disconnecting.
@property(nonatomic, readonly) FLICButtonState state;

/// The number of times the Flic has been clicked since last time it booted.
@property(nonatomic, readonly) uint32_t pressCount;

/// The revision of the firmware currently running on the Flic.
@property(nonatomic, readonly) uint32_t firmwareRevision;

/// When a Flic connects it will go through a quick cryptographic verification to ensure that it is both a genuine Flic and that it is the correct Flic.
/// Once this is completed this property will be set to YES and it is not until after that that you will start receiving click events (if any). As soon as the button disconnects
/// this will be set to NO again.
@property(nonatomic, readonly) BOOL isReady;

/// This will be the last know battery sample taken on the Flic. If this value is 0 then you should assume that no sample has yet been taken. It is important to know that
/// the voltage may fluctuate depending on many different factors, such as temperature and workload. For example, heavy usage of the LED will temporarily lower the voltage,
/// but it is likely to recover shortly after. Therefore we do not recomend to exactly translate this value into a battery percentage, instead consider showing a
/// "change the battery soon"-status in your app once the voltage goes below 2.65V.
@property(nonatomic, readonly) float batteryVoltage;

/// If this property is YES, then it means that this app's pairing with this specific Flic is no longer valid. This can for example occur if the Flic has been factory reset,
/// or if the maximum number of pairings have been reached. In this case you will need to delete the button from the manager and then scan for it again.
@property(nonatomic, readonly) BOOL isUnpaired;

/// Lets you switch between two different latency modes. For most use-cases it is recommend to keep the default FLICLatencyModeNormal.
/// FLICLatencyModeLow should ideally only be used for foreground applications, such as games, where low latency is needed. Keep in mind that the
/// energy consumption will be significantly higher in the low latency mode.
@property(nonatomic, readwrite) FLICLatencyMode latencyMode;

/// Attempts to connect the Flic. If the Flic is not available, due to either being out of range or not advertising, then it will be connected once it becomes
/// available as this call does not time out. This is often called a pending connection. It can be canceled by calling disconnect.
- (void)connect;

/// Disconnect a currently connected Flic or cancel a pending connection.
- (void)disconnect;

///Plays a series of notes on Flic Duo's buzzer.
///The button must be connected and ready. If a previous sequence is already in progress playing, that one will be aborted.
///Only works on Flic Duo with firmware revision 20 or later.
/// - Parameter notes At most 30 notes are played. Any notes beyond the first 30 are ignored.
- (void)playBuzzerSound:(NSArray<FLICButtonBuzzerNote *> *)notes;

/// Enables accelerometer streaming.
/// Only works on Flic Duo with firmware revision 20 or later.
///
/// The completion handler is not called if another call to this method or disableAccelerometerStreaming
/// occurs before the device responds.
- (void)enableAccelerometerStreamingWithConfig:(FLICButtonAccelerometerStreamingConfig *)config completionHandler:(void (^)(FLICButtonEnableAccelerometerStreamingResult result))completionHandler;

/// Enables or disables push-twist notifications for each Flic Duo button.
/// Call after buttonIsReady: on every connection; requests made while disconnected,
/// unpaired, or for a non-Duo button have no effect. Pass NO for both to disable.
- (void)enableDuoPushTwistForBigButton:(BOOL)bigButton smallButton:(BOOL)smallButton;

/// Disables accelerometer streaming.
- (void)disableAccelerometerStreaming;

/// Enables fall detection.
/// Only works on Flic Duo with firmware revision 20 or later.
/// Fall detection continuously monitors the built-in accelerometer for the pattern of a fall: a low-G event, indicating falling, followed by a high-G impact.
/// When the configured conditions are met, an event is reported through button:didUpdateFallDetection:, where accelerometer data for the fall event is delivered.
/// See https://github.com/50ButtonsEach/flic2-documentation/wiki/Fall-Detection-Documentation for more information.
/// - Parameter config: The thresholds and timing used to detect a fall.
/// - Parameter alwaysReconnect: If YES, also enables always-reconnect advertising. This is recommended for fall detection because a fall can be detected without a button press, while a button press is normally the signal that causes the Duo to advertise and reconnect after a lost connection. See setAlwaysReconnect:completionHandler: for details.
- (void)enableFallDetectionWithConfig:(FLICButtonFallDetectionConfig *)config alwaysReconnect:(BOOL)alwaysReconnect completionHandler:(void (^)(FLICButtonEnableFallDetectionResult result))completionHandler;

/// Sets whether the button should always reconnect when disconnected
/// Only works on Flic Duo with firmware revision 20 or later.
/// If set to YES, the button will always try to reconnect regardless if it has anything to report. This can be useful if you want to monitor battery levels even if the button is left unused for a long time but might have negative impact on battery performance.
/// If set to NO it typically only reconnects if pressed or lost connection.
/// This setting is persisted on the device
- (void)setAlwaysReconnect:(BOOL)alwaysReconnect completionHandler:(void (^)(FLICButtonSetAlwaysReconnectResult result))completionHandler;

/// Disables fall detection.
/// - Parameter disableAlwaysReconnect: If YES, also disables always-reconnect advertising.
- (void)disableFallDetection:(BOOL)disableAlwaysReconnect;

/// Whether the button has a mic, as reported by the button when the connection was last verified.
///
/// The value is persisted, so it is normally known also while the button is not connected. It is only unknown
/// (FLICButtonHasMicUnknown) for a button that was paired with a library version that didn't know about the mic, until
/// the button has connected and been verified with this library version. It is always known once buttonIsReady: has
/// been called.
///
/// The mic methods (configureMicWithOfflineRules:onlineRules:onlineSameAsOffline:acceptStreams:completionHandler:,
/// startMicStreamWithHostDefinedId:params:completionHandler:, stopMicStreamWithHostDefinedId:discard:completionHandler:,
/// stopMicStreamWithDeviceDefinedId:discard:completionHandler:, discardMicStreamsKeepingOngoingRecording:clearConfigs:completionHandler:,
/// getMicOfflineConfigWithCompletionHandler:)
/// report NotSupported and send nothing to the button if this returns FLICButtonHasMicNo.
- (FLICButtonHasMic)hasMic;

/// Configures the mic rules and, if acceptStreams, attaches the mic to this app.
/// Only works on buttons where hasMic returns FLICButtonHasMicYes.
///
/// Attaching is done on this app's logical connection. At most one logical connection (e.g. app using the button over the
/// BLE connection) has the mic attached at a time, and only that one receives audio. Attaching is per connection, so call
/// this with acceptStreams at every buttonIsReady: to receive audio. When attached, streams with undelivered data are
/// replayed through button:didStartMicStream:. If another logical connection attaches the mic, buttonDidDetachMic: is called.
///
/// The configuration consists of an offline rule map and an online rule map. Only the offline rules are persisted on the
/// button. The online rules are only valid as long as this logical connection lasts and has the mic attached, so they need to
/// be sent again after a reconnect or after the mic has been detached. The button is *online* while the logical connection
/// that has the mic attached is connected, and *offline* otherwise (e.g. after a disconnect, or if no app has attached the
/// mic since the button reconnected). The online rules are used for streams started while online, and the offline rules for
/// streams started while offline, which are buffered on the button until delivered.
///
/// The whole request must fit in a single packet of 128 bytes. Each rule takes 17 bytes and each distinct buzzer sound
/// 1 + 2 * (number of notes) bytes, and their sum may be at most 120 bytes. In practice this means at most 7 rules in total
/// (offline plus online), fewer if buzzer sounds are used. With onlineSameAsOffline, the rules are only sent (and counted)
/// once, so this is the way to use the same up to 7 rules both offline and online.
///
/// If the offline and online rules together don't fit, make two calls instead: one with only the offline rules
/// (onlineRules nil) and one with only the online rules (offlineRules nil). A nil rule array leaves the currently stored
/// rules of that kind unchanged. A request that doesn't fit fails with FLICButtonConfigureMicResultInvalidArguments.
///
/// - Parameter offlineRules: The offline rules, or nil to not change them. An empty array disables recording while offline.
/// - Parameter onlineRules: The online rules, or nil to not change them (or if onlineSameAsOffline). If this attaches the mic
///   and onlineRules is nil, the online rules become empty.
/// - Parameter onlineSameAsOffline: Use offlineRules as online rules too. Requires offlineRules non-nil and onlineRules nil.
/// - Parameter acceptStreams: Attach the mic and start accepting mic streams. Must be YES if online rules are included.
///   Use NO to update the offline rules while keeping the mic detached.
/// - Parameter completionHandler: Called on the main queue. On a non-success result nothing changed on the button,
///   neither the configuration nor the attachment. hasOngoingHostStream is whether there is an ongoing recording started by
///   an app with startMicStreamWithHostDefinedId:params:completionHandler:, and hostDefinedId is the ID chosen by the app for
///   it. hasBufferedData is whether there is data in the mic buffer.
- (void)configureMicWithOfflineRules:(nullable NSArray<FLICButtonMicRule *> *)offlineRules
                         onlineRules:(nullable NSArray<FLICButtonMicRule *> *)onlineRules
                 onlineSameAsOffline:(BOOL)onlineSameAsOffline
                       acceptStreams:(BOOL)acceptStreams
                   completionHandler:(void (^)(FLICButtonConfigureMicResult result, BOOL hasOngoingHostStream, uint64_t hostDefinedId, BOOL hasBufferedData))completionHandler;

/// Starts a mic stream.
/// Only works on buttons where hasMic returns FLICButtonHasMicYes.
///
/// A successful start preempts a recording stream. If the start fails, the current stream continues.
/// If this app has not attached the mic on this connection, this attaches it.
///
/// The whole request must fit in a single packet of 128 bytes. Each distinct buzzer sound in params takes
/// 1 + 2 * (number of notes) bytes, and their sum may be at most 100 bytes. For example, a single sound of up to
/// FLICButtonMicBuzzerSoundMaxNotes notes always fits, but four long sounds do not. A request that doesn't fit fails with
/// FLICButtonStartMicStreamResultInvalidArguments.
///
/// - Parameter hostDefinedId: An ID chosen by the app, which identifies the stream in FLICButtonMicStream.hostDefinedId and
///   can be used to stop it with stopMicStreamWithHostDefinedId:discard:completionHandler:, also after a reconnect. Generate
///   it randomly, to avoid collisions with streams that were already ongoing when the mic was attached.
/// - Parameter params: The stream parameters. failOfflineStart and buzzOnOfflineStart are unused (but a set buzzOnOfflineStart
///   is still sent and counts towards the size limit).
/// - Parameter completionHandler: Called on the main queue. On success, button:didStartMicStream: follows.
- (void)startMicStreamWithHostDefinedId:(uint64_t)hostDefinedId
                                 params:(FLICButtonMicStreamParams *)params
                      completionHandler:(void (^)(FLICButtonStartMicStreamResult result))completionHandler;

/// Stops a mic stream started by an app with startMicStreamWithHostDefinedId:params:completionHandler:, identified by the
/// ID chosen by the app.
/// Only works on buttons where hasMic returns FLICButtonHasMicYes.
///
/// - Parameter hostDefinedId: The ID given to startMicStreamWithHostDefinedId:params:completionHandler: (see
///   FLICButtonMicStream.hostDefinedId).
/// - Parameter discard: Also remove the stream from the button's buffer, whether it is still recording or has finished.
///   button:didEndMicStream: is not called for a discarded stream.
/// - Parameter completionHandler: Called on the main queue.
- (void)stopMicStreamWithHostDefinedId:(uint64_t)hostDefinedId
                               discard:(BOOL)discard
                     completionHandler:(void (^)(FLICButtonStopMicStreamResult result))completionHandler;

/// Stops a mic stream, identified by the ID chosen by the button.
/// Only works on buttons where hasMic returns FLICButtonHasMicYes.
///
/// - Parameter deviceDefinedId: The ID chosen by the button (see FLICButtonMicStream.deviceDefinedId).
/// - Parameter discard: Also remove the stream from the button's buffer, whether it is still recording or has finished.
///   button:didEndMicStream: is not called for a discarded stream.
/// - Parameter completionHandler: Called on the main queue.
- (void)stopMicStreamWithDeviceDefinedId:(uint64_t)deviceDefinedId
                                 discard:(BOOL)discard
                       completionHandler:(void (^)(FLICButtonStopMicStreamResult result))completionHandler;

/// Discards the mic audio buffered on the button.
/// Only works on buttons where hasMic returns FLICButtonHasMicYes.
///
/// - Parameter keepOngoingRecording: YES to only remove finished streams, NO to also stop and discard an ongoing recording.
/// - Parameter clearConfigs: Also clear the offline and online rules, so that no rule starts a stream until the mic is configured again.
/// - Parameter completionHandler: Called on the main queue. button:didEndMicStream: is not called for removed streams.
- (void)discardMicStreamsKeepingOngoingRecording:(BOOL)keepOngoingRecording
                                    clearConfigs:(BOOL)clearConfigs
                               completionHandler:(void (^)(FLICButtonDiscardMicStreamsResult result))completionHandler;

/// Reads the offline rules stored on the button. Does not attach the mic.
/// Only works on buttons where hasMic returns FLICButtonHasMicYes.
///
/// - Parameter completionHandler: Called on the main queue. offlineRules is nil unless the result is success.
- (void)getMicOfflineConfigWithCompletionHandler:(void (^)(FLICButtonGetMicOfflineConfigResult result, NSArray<FLICButtonMicRule *> * _Nullable offlineRules))completionHandler;

@end

/// The delegate of a FLICButton instance must adopt the FLICButtonDelegate protocol. All calls to the delegate methods will be on the main dispatch queue.
@protocol FLICButtonDelegate <NSObject>

/// This method is called every time the Flic establishes a new bluetooth connection. Keep in mind that you also have to wait for the buttonIsReady: before
/// the Flic is ready to be used.
///
/// - Parameter button: The FLICButton instance that the event originated from.
- (void)buttonDidConnect:(FLICButton *)button;

/// This method is called after each connection once the Flic has been cryptographically verified. You will not receive any click events before this is called.
///
/// - Parameter button: The FLICButton instance that the event originated from.
- (void)buttonIsReady:(FLICButton *)button;

/// This method is called every time the bluetooth link with the Flic is lost. This can occur for several different reasons. The most common would be that
/// the iOS device and the Flic is no longer within range of each other.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter error: This error lets you know the reason for the disconnect. An error does not necessarily mean that something went wrong.
- (void)button:(FLICButton *)button didDisconnectWithError:(NSError * _Nullable)error;

/// This method is called when a connection attempt to a button fails. This indicates that something has gone wrong and that the pending connection will not be reset.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter error: This error lets you know why the connection attempt failed.
- (void)button:(FLICButton *)button didFailToConnectWithError:(NSError * _Nullable)error;

@optional

/// A receiver for all push related events. This method is required to receive Flic Duo events.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter event: Information about the event
- (void)button:(FLICButton *)button didReceiveButtonEvent:(FLICButtonEvent *)event;

/// A receiver for accelerometer streaming data.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter accelerometerData: A batch of accelerometer samples.
- (void)button:(FLICButton *)button didReceiveAccelerometerData:(FLICButtonAccelerometerData *)accelerometerData;

/// Receives a push-twist notification. buttonInfo contains exactly two elements,
/// big button first and small button second. Disabled buttons have all flags clear.
/// angleDiff is the signed change since the previous notification; 65536 is one full turn.
- (void)button:(FLICButton *)button didReceiveDuoPushTwistNotification:(NSArray<FLICDuoPushTwistNotificationButtonInfo *> *)buttonInfo angleDiff:(int32_t)angleDiff;

/// A receiver for fall detection state updates.
///
/// This callback reports every state transition in the fall detection flow.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter event: Current fall detection state and any samples collected so far.
- (void)button:(FLICButton *)button didUpdateFallDetection:(FLICButtonFallDetectionEvent *)event;

/// A mic stream started. This happens when a stream starts, and also when the mic gets attached (see
/// configureMicWithOfflineRules:onlineRules:onlineSameAsOffline:acceptStreams:completionHandler:) and streams with undelivered
/// data are replayed.
///
/// All following button:didReceiveMicData:... calls, until button:didEndMicStream:, belong to this stream. If the connection
/// is lost or the mic is detached before that, button:didEndMicStream: is not called for this object. Instead, when the mic is
/// attached again, the stream is announced again with a new FLICButtonMicStream object. Use stream.deviceDefinedId to match it
/// with the previous one.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter stream: The stream.
- (void)button:(FLICButton *)button didStartMicStream:(FLICButtonMicStream *)stream;

/// Mic audio for the current stream: one Opus packet (RFC 6716 section 3), possibly with several frames.
/// The framework acknowledges received audio automatically.
///
/// If droppedAudio is non-zero for the first packet of a stream on this connection, the stream resumes from a later
/// position, for example after a reconnect. Then don't apply packet loss concealment: feed the decoder the packets and
/// discard the first 80 ms of output. If the first packet starts at position 0, discard stream.preSkip samples instead.
/// For later packets, a non-zero droppedAudio is a gap to fill with packet loss concealment.
/// Duplicate audio can arrive after a reconnect; discard it by position.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter opusPacket: The Opus packet.
/// - Parameter stream: The stream the audio belongs to.
/// - Parameter position: Stream position (2.5 ms units) of the start of this packet, after the dropped audio.
/// - Parameter droppedAudio: Length of dropped audio (2.5 ms units) right before this packet.
- (void)button:(FLICButton *)button didReceiveMicData:(NSData *)opusPacket forStream:(FLICButtonMicStream *)stream position:(uint64_t)position droppedAudio:(uint64_t)droppedAudio;

/// A mic stream ended and has been received completely. The end reason and total length are in the stream.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter stream: The stream.
- (void)button:(FLICButton *)button didEndMicStream:(FLICButtonMicStream *)stream;

/// Another logical connection (e.g. another app on this device) attached the mic. No more audio is delivered to this app until
/// it attaches again with configureMicWithOfflineRules:onlineRules:onlineSameAsOffline:acceptStreams:completionHandler: or
/// startMicStreamWithHostDefinedId:params:completionHandler:.
///
/// - Parameter button: The FLICButton instance that the event originated from.
- (void)buttonDidDetachMic:(FLICButton *)button;

/// The Flic registered a button down event.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter queued: Whether the event is a queued event that happened before the Flic connected or if it is a real time event.
/// - Parameter age: If the event was queued, then this will let you know the age of the event rounded to the nearest second.
- (void)button:(FLICButton *)button didReceiveButtonDown:(BOOL)queued age:(NSInteger)age;

/// The Flic registered a button up event.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter queued: Whether the event is a queued event that happened before the Flic connected or if it is a real time event.
/// - Parameter age: If the event was queued, then this will let you know the age of the event rounded to the nearest second.
- (void)button:(FLICButton *)button didReceiveButtonUp:(BOOL)queued age:(NSInteger)age;

/// The Flic registered a button click event.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter queued: Whether the event is a queued event that happened before the Flic connected or if it is a real time event.
/// - Parameter age: If the event was queued, then this will let you know the age of the event rounded to the nearest second.
- (void)button:(FLICButton *)button didReceiveButtonClick:(BOOL)queued age:(NSInteger)age;

/// The Flic registered a double click event.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter queued: Whether the event is a queued event that happened before the Flic connected or if it is a real time event.
/// - Parameter age: If the event was queued, then this will let you know the age of the event rounded to the nearest second.
- (void)button:(FLICButton *)button didReceiveButtonDoubleClick:(BOOL)queued age:(NSInteger)age;

/// The Flic registered a button hold event.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter queued: Whether the event is a queued event that happened before the Flic connected or if it is a real time event.
/// - Parameter age: If the event was queued, then this will let you know the age of the event rounded to the nearest second.
- (void)button:(FLICButton *)button didReceiveButtonHold:(BOOL)queued age:(NSInteger)age;

/// The app no longer has a valid pairing with the Flic button. The isUnpaired property will now be YES and all connection
/// attempts made will immediately fail. To fix this you need to delete the button from the manager and then re-scan it again.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter error: This will always be nil at this time.
- (void)button:(FLICButton *)button didUnpairWithError:(NSError * _Nullable)error;

/// This callback will be sent once the Flic button updates its battery voltage with a new value. Typically this will occurs a few seconds
/// after the button connects. If you show a battery indicator in you app, then this would be a good place to refresh your UI. Please
/// see the description for the batteryVoltage property for more information.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter voltage: Float representation of the latest battery voltage sample.
- (void)button:(FLICButton *)button didUpdateBatteryVoltage:(float)voltage;

/// If the nickname is updated by another app (including the official Flic app), then you will get this callback letting you know that the
/// name has changed. This may either be in real time (if multiple apps are connected at the same time), or a deayed event that
/// occurs after the button connects (if the nickname was changed while your app was not active). If your app displays this nickname,
/// then this would be a good place to refresh your UI.
///
/// - Parameter button: The FLICButton instance that the event originated from.
/// - Parameter nickname: The new nickname that was sent from the Flic.
- (void)button:(FLICButton *)button didUpdateNickname:(NSString *)nickname;

@end

NS_ASSUME_NONNULL_END
