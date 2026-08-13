#pragma once
#include <string>

namespace infra {

// Thread-safe audit logging
class Logger {
public:
    static void log(const std::string& message);
};

} // namespace infra
