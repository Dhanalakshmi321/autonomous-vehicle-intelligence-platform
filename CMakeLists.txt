cmake_minimum_required(VERSION 3.16)
project(AutonomousVehicleIntelligencePlatform VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(vehicle_platform
    src/main.cpp
    src/vehicle.cpp
    src/diagnostics.cpp
    src/ota_manager.cpp
    src/watchdog.cpp
)

target_include_directories(vehicle_platform PRIVATE include)
target_compile_options(vehicle_platform PRIVATE -Wall -Wextra -Wpedantic)

add_executable(platform_tests
    tests/test_main.cpp
    src/vehicle.cpp
    src/diagnostics.cpp
    src/ota_manager.cpp
    src/watchdog.cpp
)
target_include_directories(platform_tests PRIVATE include)
target_compile_options(platform_tests PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
add_test(NAME platform_tests COMMAND platform_tests)
