#include "controller/DeviceController.h"
#include "infra/Logger.h"
#include <thread>
#include <chrono>
#include <string>

namespace {
std::string stateName(fsm::StateId id) {
    switch (id) {
        case fsm::StateId::Init:      return "Init";
        case fsm::StateId::SelfTest:  return "SelfTest";
        case fsm::StateId::Idle:      return "Idle";
        case fsm::StateId::Measuring: return "Measuring";
        case fsm::StateId::Alarm:     return "Alarm";
        case fsm::StateId::Fault:     return "Fault";
        case fsm::StateId::Shutdown:  return "Shutdown";
        default:                      return "Unknown";
    }
}

std::string eventName(fsm::EventType e) {
    switch (e) {
        case fsm::EventType::Start:              return "Start";
        case fsm::EventType::SelfTestPassed:     return "SelfTestPassed";
        case fsm::EventType::SelfTestFailed:     return "SelfTestFailed";
        case fsm::EventType::MeasurementStart:   return "MeasurementStart";
        case fsm::EventType::MeasurementComplete:return "MeasurementComplete";
        case fsm::EventType::ThresholdExceeded:  return "ThresholdExceeded";
        case fsm::EventType::Timeout:            return "Timeout";
        case fsm::EventType::FaultDetected:      return "FaultDetected";
        case fsm::EventType::Reset:              return "Reset";
        case fsm::EventType::Stop:               return "Stop";
        default:                                 return "Unknown";
    }
}
}

namespace controller {

DeviceController::DeviceController()
    : fsm_(fsm::StateId::Init) {}

void DeviceController::run() {
    using namespace std::chrono_literals;

    infra::Logger::log("System Booting");
    fsm::StateId prev = fsm_.currentState();
    infra::Logger::log("Initial State: " + stateName(prev));

    auto process = [&](fsm::EventType e, const std::string& why) {
        infra::Logger::log("[EVENT] " + why);
        fsm::StateId before = fsm_.currentState();
        fsm_.handleEvent({e});
        fsm::StateId after = fsm_.currentState();
        if (before == after) {
            infra::Logger::log(
                "ILLEGAL EVENT: " + eventName(e) +
                " ignored in state " + stateName(before)
            );
        }
        auto cur = after;
        if (cur != prev) {
            infra::Logger::log("TRANSITION: " + stateName(prev) + " -> " + stateName(cur));
            prev = cur;
        } else {
            infra::Logger::log("NO-OP (illegal/ignored)");
        }
        std::this_thread::sleep_for(100ms);
    };

    // Happy path
    process(fsm::EventType::Start, "User pressed Start");
    process(fsm::EventType::SelfTestPassed, "Self-test passed");
    process(fsm::EventType::MeasurementStart, "Measurement started");
    process(fsm::EventType::MeasurementComplete, "Measurement complete");

    // Illegal transition demo
    process(fsm::EventType::MeasurementComplete, "Spurious completion in Idle");

    // Fault & recovery
    process(fsm::EventType::FaultDetected, "Injected hardware fault");
    process(fsm::EventType::Reset, "User reset");

    // Stop
    process(fsm::EventType::Stop, "User stop");

    infra::Logger::log("System Halted");
}

} // namespace controller
