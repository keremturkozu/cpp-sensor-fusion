#pragma once

#include "sensor_fusion/common/thread_safe_queue.hpp"
#include "sensor_fusion/common/types.hpp"

#include <atomic>
#include <thread>

namespace sf {

class FusionEngine {
public:
    struct Config {
        double alpha{0.02}; // complementary filter position correction gain per GPS sample
        std::size_t queue_capacity{1024};
    };

    FusionEngine();
    explicit FusionEngine(const Config &config);
    ~FusionEngine();

    void start();
    void stop();

    void submitGps(const GpsSample &s);
    void submitImu(const ImuSample &s);
    void submitTemp(const TempSample &s);

private:
    void loop();

    Config cfg_;
    ThreadSafeQueue<GpsSample> gps_q_;
    ThreadSafeQueue<ImuSample> imu_q_;
    ThreadSafeQueue<TempSample> temp_q_;

    std::atomic<bool> running_{false};
    std::thread thread_;

    FusedState2D state_{};
    bool state_initialized_{false};
};

} // namespace sf


