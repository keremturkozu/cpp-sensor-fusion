#include "sensor_fusion/fusion/fusion_engine.hpp"

#include <chrono>

namespace sf {

FusionEngine::FusionEngine()
    : FusionEngine(Config{}) {}

FusionEngine::FusionEngine(const Config &config)
    : cfg_(config),
      gps_q_(cfg_.queue_capacity),
      imu_q_(cfg_.queue_capacity),
      temp_q_(cfg_.queue_capacity) {}

FusionEngine::~FusionEngine() { stop(); }

void FusionEngine::start() {
    if (running_) return;
    running_ = true;
    thread_ = std::thread(&FusionEngine::loop, this);
}

void FusionEngine::stop() {
    if (!running_) return;
    running_ = false;
    gps_q_.shutdown();
    imu_q_.shutdown();
    temp_q_.shutdown();
    if (thread_.joinable()) thread_.join();
}

void FusionEngine::submitGps(const GpsSample &s) { gps_q_.push(s); }
void FusionEngine::submitImu(const ImuSample &s) { imu_q_.push(s); }
void FusionEngine::submitTemp(const TempSample &s) { temp_q_.push(s); }

void FusionEngine::loop() {
    using namespace std::chrono;
    auto last_tp = SteadyClock::now();

    while (running_) {
        auto now = SteadyClock::now();
        double dt = duration<double>(now - last_tp).count();
        if (dt <= 0.0) dt = 1e-3;
        last_tp = now;

        // Integrate IMU to update velocity and position
        if (auto imu_opt = imu_q_.pop()) {
            const auto &imu = *imu_opt;
            if (!state_initialized_) {
                state_.timestamp = imu.timestamp;
                state_.position_m = {0.0, 0.0};
                state_.velocity_mps = {0.0, 0.0};
                state_initialized_ = true;
            }
            // simple integration
            state_.velocity_mps.x += imu.accel_mps2.x * dt;
            state_.velocity_mps.y += imu.accel_mps2.y * dt;
            state_.position_m.x += state_.velocity_mps.x * dt;
            state_.position_m.y += state_.velocity_mps.y * dt;
            state_.timestamp = imu.timestamp;
        }

        // GPS correction via complementary filter
        if (auto gps_opt = gps_q_.pop()) {
            const auto &gps = *gps_opt;
            if (!state_initialized_) {
                state_.timestamp = gps.timestamp;
                state_.position_m = gps.position_m;
                state_.velocity_mps = {0.0, 0.0};
                state_initialized_ = true;
            }
            double a = cfg_.alpha;
            state_.position_m.x = (1.0 - a) * state_.position_m.x + a * gps.position_m.x;
            state_.position_m.y = (1.0 - a) * state_.position_m.y + a * gps.position_m.y;
            state_.timestamp = gps.timestamp;
        }

        // Temperature drift capture
        if (auto temp_opt = temp_q_.pop()) {
            state_.temperature_c = temp_opt->temperature_c;
        }
    }
}

} // namespace sf


