#pragma once
#include <chrono>

namespace common {
// Standardized monotonic timestamp
using Timestamp = std::chrono::steady_clock::time_point;
}
