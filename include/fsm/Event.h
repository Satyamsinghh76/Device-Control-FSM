#pragma once

namespace fsm {

// Canonical list of stimuli (facts)
enum class EventType {
    Start,
    SelfTestPassed,
    SelfTestFailed,
    MeasurementStart,
    MeasurementComplete,
    ThresholdExceeded,
    Timeout,
    FaultDetected,
    Reset,
    Stop
};

struct Event {
    EventType type;
};

} // namespace fsm
