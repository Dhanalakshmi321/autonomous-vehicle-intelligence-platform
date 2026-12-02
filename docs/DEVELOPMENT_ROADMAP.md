# Suggested development roadmap

Use this roadmap to understand and extend the code instead of treating it as a black box.

## Phase 1 — Understand the C++ design
- Read `include/vehicle.hpp` and `src/vehicle.cpp`.
- Trace how `VehicleTelemetry` is updated and consumed.
- Explain why declarations and definitions are separated.

## Phase 2 — Diagnostics
- Read `diagnostics.hpp/.cpp`.
- Explain how a DTC is activated, deduplicated, and cleared.
- Add a new fault rule and a test for it.

## Phase 3 — OTA state machine
- Draw the states and legal transitions in `ota_manager.hpp/.cpp`.
- Add tests for invalid transitions and simulated rollback.
- Research signed firmware manifests and A/B update design.

## Phase 4 — Watchdog and reliability
- Read `watchdog.hpp/.cpp`.
- Add a test for heartbeat recovery.
- Research Linux process supervision and `/dev/watchdog`.

## Phase 5 — Linux and automotive integration
- Add a virtual CAN adapter with Linux SocketCAN (`vcan`).
- Add a documented subset of UDS services.
- Add a TCP telemetry service and a thread-safe event queue.

## Phase 6 — Professional engineering
- Add GoogleTest or Catch2, clang-format, clang-tidy, and sanitizers.
- Add GitHub Actions CI.
- Add SHA-256 and digital-signature verification using OpenSSL.
- Add persistent diagnostic history with SQLite.
- Document performance measurements and limitations.
