#include "infra/Timer.h"

namespace infra {

bool Timer::expired(std::chrono::steady_clock::time_point start,
                    std::chrono::milliseconds duration) {
    return (std::chrono::steady_clock::now() - start) >= duration;
}

} // namespace infra
