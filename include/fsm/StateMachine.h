#pragma once
#include "fsm/State.h"
#include "fsm/Event.h"

namespace fsm {

// Pure deterministic FSM engine
class StateMachine {
public:
    explicit StateMachine(StateId initial) noexcept;

    // Applies a transition if legal; ignores otherwise
    void handleEvent(const Event& event);

    StateId currentState() const noexcept;

private:
    StateId current_;
};

} // namespace fsm
