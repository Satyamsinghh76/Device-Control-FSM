#include "infra/Logger.h"
#include <iostream>
#include <mutex>

namespace infra {

static std::mutex log_mutex;

void Logger::log(const std::string& message) {
    std::lock_guard<std::mutex> lock(log_mutex);
    std::cout << "[LOG] " << message << std::endl;
}

} // namespace infra
