#include "fsm/StateMachine.h"
#include "fsm/Transition.h"

namespace fsm {

StateMachine::StateMachine(StateId initial) noexcept
    : current_(initial) {}

void StateMachine::handleEvent(const Event& event) {
    // Illegal events are deliberately ignored to preserve deterministic safety
    if (auto next = lookupTransition(current_, event.type)) {
        current_ = *next;
    }
}

StateId StateMachine::currentState() const noexcept {
    return current_;
}

} // namespace fsm
