#pragma once
#include <chrono>

namespace infra {

// Time abstraction to keep chrono out of core logic
class Timer {
public:
    static bool expired(std::chrono::steady_clock::time_point start,
                        std::chrono::milliseconds duration);
};

} // namespace infra
