#include "sensor_fusion/sensors/fake_gps_sensor.hpp"

#include <chrono>
#include <cmath>

namespace sf {

FakeGpsSensor::FakeGpsSensor(double sample_rate_hz, double noise_std_m)
    : sample_period_s_(1.0 / sample_rate_hz),
      noise_std_m_(noise_std_m),
      rng_(std::random_device{}()),
      noise_(0.0, noise_std_m_) {}

FakeGpsSensor::~FakeGpsSensor() { stop(); }

void FakeGpsSensor::start(Callback on_sample) {
    if (running_) return;
    callback_ = std::move(on_sample);
    running_ = true;
    thread_ = std::thread(&FakeGpsSensor::run, this);
}

void FakeGpsSensor::stop() {
    if (!running_) return;
    running_ = false;
    if (thread_.joinable()) thread_.join();
}

void FakeGpsSensor::run() {
    using namespace std::chrono;
    auto next_tp = SteadyClock::now();
    double t = 0.0;
    while (running_) {
        next_tp += duration_cast<SteadyClock::duration>(duration<double>(sample_period_s_));

        // Simulate motion on a circle path slowly
        position_.x = 10.0 * std::cos(t);
        position_.y = 10.0 * std::sin(t);
        t += sample_period_s_ * 0.3;

        GpsSample s;
        s.timestamp = SteadyClock::now();
        s.position_m.x = position_.x + noise_(rng_);
        s.position_m.y = position_.y + noise_(rng_);
        s.accuracy_m = noise_std_m_ * 2.0;
        if (callback_) callback_(s);

        std::this_thread::sleep_until(next_tp);
    }
}

} // namespace sf



