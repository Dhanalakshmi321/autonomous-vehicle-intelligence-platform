# Autonomous Vehicle Intelligence & Embedded Diagnostics Platform

A software-only, C++17 automotive embedded-software portfolio project. It simulates vehicle telemetry, ECU health, diagnostic trouble codes (DTCs), an OTA update workflow, and watchdog supervision on a Linux computer.

> **Important scope note:** This repository is an educational simulator, not production vehicle software. It does not connect to a real vehicle, implement a certified UDS stack, transmit real CAN frames, or install firmware on hardware. The OTA workflow models the states and safety checks; its image verification uses a deterministic demo checksum, not cryptographic authentication.

## Features

- Virtual vehicle telemetry: speed, engine temperature, battery voltage, and engine RPM.
- ECU status simulation and periodic health monitoring.
- Rule-based diagnostic trouble code (DTC) detection and recovery.
- OTA update state machine with image validation, staged installation, and rollback simulation.
- Watchdog heartbeat supervision with missed-heartbeat detection.
- Modular C++17 design, CMake build, and unit-style tests.
- Runs without external libraries or physical hardware.

## Architecture

```text
+------------------------------+
|       Vehicle Simulator      |
| speed / RPM / temp / battery |
+---------------+--------------+
                |
                v
+------------------------------+
|         Vehicle Model        |
| telemetry + virtual ECU state|
+----------+-------------------+
           |
      +----+-------------------------+
      |              |               |
      v              v               v
+-----------+  +-------------+  +------------+
| Diagnostics|  | OTA Manager |  |  Watchdog  |
| DTC rules  |  | update flow |  | heartbeat  |
+------+-----+  +------+------+  +------+-----+
       |               |                |
       +---------------+----------------+
                       |
                       v
             Console status report
```

## Requirements

- Linux (Ubuntu recommended), macOS, or Windows with a C++17 compiler.
- CMake 3.16 or newer.
- GCC 9+, Clang 10+, or a compatible C++17 compiler.

Ubuntu installation:

```bash
sudo apt update
sudo apt install build-essential cmake git
```

## Build and run

From the repository root:

```bash
cmake -S . -B build
cmake --build build -j
./build/vehicle_platform
```

Run for a chosen number of simulation cycles:

```bash
./build/vehicle_platform 20
```

Each cycle represents one simulated monitoring interval. The simulator deliberately injects a few abnormal readings so that diagnostic behaviour can be observed.

## Run tests

```bash
ctest --test-dir build --output-on-failure
```

Or run the test executable directly:

```bash
./build/platform_tests
```

## Example output

```text
============================================================
 AUTONOMOUS VEHICLE INTELLIGENCE & EMBEDDED DIAGNOSTICS
============================================================
[INFO] Starting virtual vehicle...
[TELEMETRY] speed=42 km/h | rpm=1800 | temp=91 C | battery=12.5 V
[ECU] Powertrain ECU: ONLINE
[DIAGNOSTIC] No active faults
[OTA] Update package validated. Ready to stage.
[WATCHDOG] Heartbeat received from VehicleMonitor
...
[FAULT] P0217 - Engine coolant temperature too high
[DIAGNOSTIC] Active DTC count: 1
```

Exact values and cycle numbers depend on the run.

## Repository layout

```text
autonomous-vehicle-intelligence-platform/
├── CMakeLists.txt
├── .gitignore
├── LICENSE
├── README.md
├── include/
│   ├── diagnostics.hpp
│   ├── ota_manager.hpp
│   ├── vehicle.hpp
│   └── watchdog.hpp
├── src/
│   ├── diagnostics.cpp
│   ├── main.cpp
│   ├── ota_manager.cpp
│   ├── vehicle.cpp
│   └── watchdog.cpp
├── tests/
│   └── test_main.cpp
└── docs/
    ├── ARCHITECTURE.md
    └── DEVELOPMENT_ROADMAP.md
```

## Engineering concepts demonstrated

- C++ classes, encapsulation, enums, const-correctness, and standard library containers.
- Separation of interface (`.hpp`) and implementation (`.cpp`).
- Deterministic simulation and rule-based fault detection.
- State-machine design for OTA update lifecycle.
- Heartbeat monitoring and fault supervision.
- Build automation and repeatable tests with CMake/CTest.

## Planned engineering extensions

These are future enhancements, not features already implemented:

1. Add a Linux SocketCAN adapter using `vcan` for virtual CAN frames.
2. Implement a subset of UDS services (for example, Diagnostic Session Control and Read/ Clear DTC) over a clearly documented transport.
3. Add TCP client/server telemetry transport and MQTT integration.
4. Replace demo image checksum with SHA-256 and signed-manifest verification using OpenSSL.
5. Add persistent event storage using SQLite.
6. Add multithreaded ECU workers and thread-safe event queues.
7. Add CI with GitHub Actions, static analysis, and code coverage.

## Safety and disclaimer

This project is intended for learning and portfolio demonstration only. Do not connect it to a real vehicle or use it to control safety-critical systems. Real automotive software requires applicable standards, safety engineering, security review, hardware validation, and OEM-specific requirements.
