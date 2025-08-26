#pragma once

#include "sensor_fusion/common/types.hpp"
#include "sensor_fusion/sensors/i_sensor.hpp"

#include <atomic>
#include <random>
#include <thread>

namespace sf {

class FakeImuSensor : public ISensor<ImuSample> {
public:
    explicit FakeImuSensor(double sample_rate_hz = 50.0, double noise_std_mps2 = 0.2);
    ~FakeImuSensor() override;

    void start(Callback on_sample) override;
    void stop() override;

private:
    void run();

    double sample_period_s_;
    double noise_std_mps2_;
    std::atomic<bool> running_{false};
    std::thread thread_;
    Callback callback_;
    std::mt19937 rng_;
    std::normal_distribution<double> noise_;
};

} // namespace sf



