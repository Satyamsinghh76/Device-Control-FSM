#include "fsm/Transition.h"
#include <array>

namespace fsm {

// Fixed, compile-time transition table
static constexpr std::array<Transition, 13> TRANSITIONS = {{
    // Startup
    { StateId::Init,      EventType::Start,              StateId::SelfTest },

    // Self-test
    { StateId::SelfTest,  EventType::SelfTestPassed,     StateId::Idle },
    { StateId::SelfTest,  EventType::SelfTestFailed,     StateId::Fault },

    // Normal operation
    { StateId::Idle,      EventType::MeasurementStart,   StateId::Measuring },

    // Measurement flow
    { StateId::Measuring, EventType::MeasurementComplete,StateId::Idle },
    { StateId::Measuring, EventType::ThresholdExceeded,  StateId::Alarm },
    { StateId::Measuring, EventType::Timeout,            StateId::Fault },

    // Alarm handling
    { StateId::Alarm,     EventType::Reset,              StateId::Idle },

    // Fault handling
    { StateId::Fault,     EventType::Reset,              StateId::Init },

    // Global Stop semantics
    { StateId::Idle,      EventType::Stop,               StateId::Shutdown },
    { StateId::Alarm,     EventType::Stop,               StateId::Shutdown },
    { StateId::Fault,     EventType::Stop,               StateId::Shutdown },

    // Fault injection
    { StateId::Idle,      EventType::FaultDetected,      StateId::Fault }
}};

std::optional<StateId> lookupTransition(StateId from, EventType event) {
    for (const auto& t : TRANSITIONS) {
        if (t.from == from && t.event == event) {
            return t.to;
        }
    }
    return std::nullopt;
}

} // namespace fsm
