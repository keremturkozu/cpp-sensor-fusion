#include "sensor_fusion/common/types.hpp"
#include "sensor_fusion/fusion/fusion_engine.hpp"
#include "sensor_fusion/sensors/fake_gps_sensor.hpp"
#include "sensor_fusion/sensors/fake_imu_sensor.hpp"
#include "sensor_fusion/sensors/fake_temp_sensor.hpp"

#include <atomic>
#include <chrono>
#include <csignal>
#include <iostream>
#include <thread>

using namespace std::chrono_literals;

static std::atomic<bool> g_stop{false};

void handle_sigint(int) { g_stop = true; }

int main() {
    std::signal(SIGINT, handle_sigint);

    sf::FusionEngine engine({.alpha = 0.08, .queue_capacity = 4096});
    sf::FakeGpsSensor gps(5.0, 1.2);
    sf::FakeImuSensor imu(100.0, 0.15);
    sf::FakeTempSensor temp(1.0);

    engine.start();

    gps.start([&](const sf::GpsSample &s) { engine.submitGps(s); });
    imu.start([&](const sf::ImuSample &s) { engine.submitImu(s); });
    temp.start([&](const sf::TempSample &s) { engine.submitTemp(s); });

    auto start_tp = sf::SteadyClock::now();
    while (!g_stop) {
        std::this_thread::sleep_for(500ms);
        auto elapsed = std::chrono::duration<double>(sf::SteadyClock::now() - start_tp).count();
        (void)elapsed;
        // In a more complete example, we would expose a thread-safe getter for state.
        // For this minimal demo, we just show that the system runs until Ctrl+C.
        std::cout << "." << std::flush;
    }

    gps.stop();
    imu.stop();
    temp.stop();
    engine.stop();

    std::cout << "\nStopped.\n";
    return 0;
}



