#include "fsm/StateMachine.h"
#include <iostream>
#include <cassert>
#include <string>

// Simple Test Harness
#define ASSERT_STATE(fsm, expected) \
    do { \
        if (fsm.currentState() != expected) { \
            std::cerr << "[FAIL] Line " << __LINE__ << ": Expected State " \
                      << static_cast<int>(expected) << ", got " \
                      << static_cast<int>(fsm.currentState()) << "\n"; \
            std::exit(1); \
        } \
    } while(0)

using namespace fsm;

void test_happy_path() {
    std::cout << "[TEST] Happy Path... ";
    
    // 1. Setup
    StateMachine fsm(StateId::Init);
    ASSERT_STATE(fsm, StateId::Init);

    // 2. Stimulate & Verify
    fsm.handleEvent({EventType::Start});
    ASSERT_STATE(fsm, StateId::SelfTest);

    fsm.handleEvent({EventType::SelfTestPassed});
    ASSERT_STATE(fsm, StateId::Idle);

    fsm.handleEvent({EventType::MeasurementStart});
    ASSERT_STATE(fsm, StateId::Measuring);

    fsm.handleEvent({EventType::MeasurementComplete});
    ASSERT_STATE(fsm, StateId::Idle);

    std::cout << "PASSED\n";
}

void test_illegal_transition_ignored() {
    std::cout << "[TEST] Illegal Transition Safety... ";
    
    StateMachine fsm(StateId::Idle);
    
    // Try to "Complete Measurement" while in Idle (Impossible)
    fsm.handleEvent({EventType::MeasurementComplete});
    
    // State should NOT change (Deterministic Rejection)
    ASSERT_STATE(fsm, StateId::Idle);

    std::cout << "PASSED\n";
}

void test_timeout_handling() {
    std::cout << "[TEST] Timeout Logic... ";
    
    StateMachine fsm(StateId::Measuring);
    
    // Trigger the Timeout event (which we added specifically for this)
    fsm.handleEvent({EventType::Timeout});
    
    // Should go to Fault
    ASSERT_STATE(fsm, StateId::Fault);

    std::cout << "PASSED\n";
}

void test_global_stop() {
    std::cout << "[TEST] Global Stop Semantics... ";
    
    // Case A: Stop from Idle
    {
        StateMachine fsm(StateId::Idle);
        fsm.handleEvent({EventType::Stop});
        ASSERT_STATE(fsm, StateId::Shutdown);
    }

    // Case B: Stop from Fault
    {
        StateMachine fsm(StateId::Fault);
        fsm.handleEvent({EventType::Stop});
        ASSERT_STATE(fsm, StateId::Shutdown);
    }

    std::cout << "PASSED\n";
}

void test_fault_recovery() {
    std::cout << "[TEST] Fault Recovery... ";
    
    StateMachine fsm(StateId::Fault);
    
    // Reset should go back to Init (reboot)
    fsm.handleEvent({EventType::Reset});
    ASSERT_STATE(fsm, StateId::Init);

    std::cout << "PASSED\n";
}

int main() {
    std::cout << "--- Starting Unit Verification ---\n";
    
    test_happy_path();
    test_illegal_transition_ignored();
    test_timeout_handling();
    test_global_stop();
    test_fault_recovery();
    
    std::cout << "--- All Tests Passed ---\n";
    return 0;
}