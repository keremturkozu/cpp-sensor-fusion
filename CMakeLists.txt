cmake_minimum_required(VERSION 3.20)

project(cpp_sensor_fusion
  VERSION 0.1.0
  DESCRIPTION "Embedded-friendly C++17 Sensor Fusion Library with threaded fake sensors"
  LANGUAGES CXX)

option(BUILD_EXAMPLES "Build example applications" ON)
option(BUILD_TESTS "Build tests" ON)
option(ENABLE_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
option(ENABLE_ASAN "Enable AddressSanitizer" OFF)
option(ENABLE_UBSAN "Enable UndefinedBehaviorSanitizer" OFF)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(GNUInstallDirs)

add_library(sensor_fusion
  
  src/fusion/fusion_engine.cpp
  src/sensors/fake_gps_sensor.cpp
  src/sensors/fake_imu_sensor.cpp
  src/sensors/fake_temp_sensor.cpp
)

target_include_directories(sensor_fusion
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

target_compile_features(sensor_fusion PUBLIC cxx_std_17)

function(target_apply_warnings target)
  if (MSVC)
    target_compile_options(${target} PRIVATE /W4)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    if (ENABLE_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()

target_apply_warnings(sensor_fusion)

if (ENABLE_ASAN AND NOT MSVC)
  target_compile_options(sensor_fusion PUBLIC -fsanitize=address)
  target_link_options(sensor_fusion PUBLIC -fsanitize=address)
endif()

if (ENABLE_UBSAN AND NOT MSVC)
  target_compile_options(sensor_fusion PUBLIC -fsanitize=undefined)
  target_link_options(sensor_fusion PUBLIC -fsanitize=undefined)
endif()

if (BUILD_EXAMPLES)
  add_executable(realtime_demo examples/realtime_demo.cpp)
  target_link_libraries(realtime_demo PRIVATE sensor_fusion)
  target_apply_warnings(realtime_demo)
endif()

if (BUILD_TESTS)
  add_executable(basic_tests tests/basic_tests.cpp)
  target_link_libraries(basic_tests PRIVATE sensor_fusion)
  target_apply_warnings(basic_tests)
  enable_testing()
  add_test(NAME basic_tests COMMAND basic_tests)
endif()

install(TARGETS sensor_fusion
  EXPORT sensor_fusionTargets
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(EXPORT sensor_fusionTargets
  FILE sensor_fusionTargets.cmake
  NAMESPACE sensor_fusion::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/sensor_fusion)