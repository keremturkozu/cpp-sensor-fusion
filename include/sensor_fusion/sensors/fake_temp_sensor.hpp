#pragma once

#include "sensor_fusion/common/types.hpp"
#include "sensor_fusion/sensors/i_sensor.hpp"

#include <atomic>
#include <thread>

namespace sf {

class FakeTempSensor : public ISensor<TempSample> {
public:
    explicit FakeTempSensor(double sample_rate_hz = 1.0);
    ~FakeTempSensor() override;

    void start(Callback on_sample) override;
    void stop() override;

private:
    void run();

    double sample_period_s_;
    std::atomic<bool> running_{false};
    std::thread thread_;
    Callback callback_;
    double temp_c_{25.0};
    double drift_per_s_{0.002};
};

} // namespace sf



