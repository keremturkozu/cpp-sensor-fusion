#pragma once

#include "sensor_fusion/common/types.hpp"
#include "sensor_fusion/sensors/i_sensor.hpp"

#include <atomic>
#include <random>
#include <thread>

namespace sf {

class FakeGpsSensor : public ISensor<GpsSample> {
public:
    explicit FakeGpsSensor(double sample_rate_hz = 5.0, double noise_std_m = 1.5);
    ~FakeGpsSensor() override;

    void start(Callback on_sample) override;
    void stop() override;

private:
    void run();

    double sample_period_s_;
    double noise_std_m_;
    std::atomic<bool> running_{false};
    std::thread thread_;
    Callback callback_;
    std::mt19937 rng_;
    std::normal_distribution<double> noise_;
    Vec2 position_{0.0, 0.0};
};

} // namespace sf



