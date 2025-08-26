#include "sensor_fusion/sensors/fake_imu_sensor.hpp"

#include <chrono>
#include <cmath>

namespace sf {

FakeImuSensor::FakeImuSensor(double sample_rate_hz, double noise_std_mps2)
    : sample_period_s_(1.0 / sample_rate_hz),
      noise_std_mps2_(noise_std_mps2),
      rng_(std::random_device{}()),
      noise_(0.0, noise_std_mps2_) {}

FakeImuSensor::~FakeImuSensor() { stop(); }

void FakeImuSensor::start(Callback on_sample) {
    if (running_) return;
    callback_ = std::move(on_sample);
    running_ = true;
    thread_ = std::thread(&FakeImuSensor::run, this);
}

void FakeImuSensor::stop() {
    if (!running_) return;
    running_ = false;
    if (thread_.joinable()) thread_.join();
}

void FakeImuSensor::run() {
    using namespace std::chrono;
    auto next_tp = SteadyClock::now();
    double t = 0.0;
    while (running_) {
        next_tp += duration_cast<SteadyClock::duration>(duration<double>(sample_period_s_));

        // Simulate centripetal acceleration of circular motion r=10, angular vel ~0.3 rad/s
        double omega = 0.3; // rad/s
        double r = 10.0; // m
        double ax = -r * omega * omega * std::cos(omega * t);
        double ay = -r * omega * omega * std::sin(omega * t);
        t += sample_period_s_;

        ImuSample s;
        s.timestamp = SteadyClock::now();
        s.accel_mps2.x = ax + noise_(rng_);
        s.accel_mps2.y = ay + noise_(rng_);
        if (callback_) callback_(s);

        std::this_thread::sleep_until(next_tp);
    }
}

} // namespace sf



