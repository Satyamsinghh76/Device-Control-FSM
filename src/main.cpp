#include "controller/DeviceController.h"
#include <iostream>

int main() {
    try {
        controller::DeviceController device;
        device.run();
    } catch (const std::exception& e) {
        // Last line of defense for unhandled errors
        std::cerr << "CRITICAL FAILURE: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "CRITICAL FAILURE: Unknown error" << std::endl;
        return 2;
    }
    return 0;
}