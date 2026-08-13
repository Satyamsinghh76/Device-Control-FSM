#pragma once

namespace fsm {

// Canonical list of all device states
enum class StateId {
    Init,
    SelfTest,
    Idle,
    Measuring,
    Alarm,
    Fault,
    Shutdown
};

} // namespace fsm
