#include "sensor_fusion/sensors/fake_temp_sensor.hpp"

#include <chrono>

namespace sf {

FakeTempSensor::FakeTempSensor(double sample_rate_hz)
    : sample_period_s_(1.0 / sample_rate_hz) {}

FakeTempSensor::~FakeTempSensor() { stop(); }

void FakeTempSensor::start(Callback on_sample) {
    if (running_) return;
    callback_ = std::move(on_sample);
    running_ = true;
    thread_ = std::thread(&FakeTempSensor::run, this);
}

void FakeTempSensor::stop() {
    if (!running_) return;
    running_ = false;
    if (thread_.joinable()) thread_.join();
}

void FakeTempSensor::run() {
    using namespace std::chrono;
    auto next_tp = SteadyClock::now();
    while (running_) {
        next_tp += duration_cast<SteadyClock::duration>(duration<double>(sample_period_s_));

        temp_c_ += drift_per_s_ * sample_period_s_;
        TempSample s;
        s.timestamp = SteadyClock::now();
        s.temperature_c = temp_c_;
        if (callback_) callback_(s);

        std::this_thread::sleep_until(next_tp);
    }
}

} // namespace sf



