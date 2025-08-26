#include "sensor_fusion/common/thread_safe_queue.hpp"
#include "sensor_fusion/common/types.hpp"
#include "sensor_fusion/fusion/fusion_engine.hpp"
#include "sensor_fusion/sensors/fake_gps_sensor.hpp"
#include "sensor_fusion/sensors/fake_imu_sensor.hpp"
#include "sensor_fusion/sensors/fake_temp_sensor.hpp"

#include <chrono>
#include <iostream>
#include <thread>

int main() {
    sf::FusionEngine engine({.alpha = 0.1, .queue_capacity = 256});
    sf::FakeGpsSensor gps(4.0, 1.0);
    sf::FakeImuSensor imu(60.0, 0.2);
    sf::FakeTempSensor temp(1.0);

    engine.start();
    gps.start([&](const sf::GpsSample &s) { engine.submitGps(s); });
    imu.start([&](const sf::ImuSample &s) { engine.submitImu(s); });
    temp.start([&](const sf::TempSample &s) { engine.submitTemp(s); });

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    gps.stop();
    imu.stop();
    temp.stop();
    engine.stop();

    std::cout << "basic_tests: OK\n";
    return 0;
}


