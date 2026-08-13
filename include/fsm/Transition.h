#pragma once
#include "fsm/State.h"
#include "fsm/Event.h"
#include <optional>

namespace fsm {

// One row in the transition table
struct Transition {
    StateId from;
    EventType event;
    StateId to;
};

// Lookup next state; nullopt => illegal transition
std::optional<StateId> lookupTransition(StateId from, EventType event);

} // namespace fsm
