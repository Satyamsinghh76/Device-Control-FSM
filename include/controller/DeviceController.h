#pragma once
#include "fsm/StateMachine.h"

namespace controller {

// Orchestrator: bridges OS / logging to the pure FSM
class DeviceController {
public:
    DeviceController();
    void run();

private:
    fsm::StateMachine fsm_;   // ✅ RESTORED
};

} // namespace controller
