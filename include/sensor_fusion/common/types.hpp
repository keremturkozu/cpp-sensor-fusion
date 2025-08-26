#pragma once

#include <array>
#include <chrono>
#include <cstdint>
#include <optional>
#include <string>

namespace sf {

using SteadyClock = std::chrono::steady_clock;
using TimePoint = std::chrono::time_point<SteadyClock>;

struct Vec2 {
    double x{0.0};
    double y{0.0};
};

struct GpsSample {
    TimePoint timestamp;
    Vec2 position_m; // meters
    double accuracy_m{3.0};
};

struct ImuSample {
    TimePoint timestamp;
    Vec2 accel_mps2; // m/s^2
};

struct TempSample {
    TimePoint timestamp;
    double temperature_c{25.0};
};

struct FusedState2D {
    TimePoint timestamp;
    Vec2 position_m{};
    Vec2 velocity_mps{};
    double temperature_c{25.0};
};

} // namespace sf



