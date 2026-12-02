# Architecture and module responsibilities

## 1. Vehicle model

`Vehicle` owns a `VehicleTelemetry` structure and updates deterministic simulated measurements. Deterministic input makes test failures reproducible. In a hardware-backed system, this boundary would be replaced or extended by sensor, CAN, or other vehicle-network adapters.

## 2. Diagnostics

`Diagnostics` evaluates telemetry against demonstration thresholds and maintains a list of diagnostic trouble codes. A code is activated once and marked inactive when its condition clears. Production DTC handling requires OEM-specific definitions, fault qualification/debounce, freeze-frame data, persistence, and standardized diagnostic communication.

## 3. OTA manager

`OtaManager` models the lifecycle:

```text
IDLE -> DOWNLOADED -> VALIDATED -> STAGED -> INSTALLED
                                          \-> ROLLED BACK
```

The current validation argument is intentionally a test hook. A real updater must authenticate a signed manifest and image, enforce anti-rollback policy, write to an inactive partition, verify the written image, and confirm successful boot before committing.

## 4. Watchdog

`Watchdog` models application heartbeats and missed-heartbeat thresholds. It is not a hardware watchdog driver. On Linux, a production implementation may integrate with `/dev/watchdog`, systemd supervision, or a platform-specific watchdog service.

## 5. Main application

`main.cpp` coordinates the simulation and prints telemetry, ECU status, diagnostics, OTA, and watchdog events. In a larger implementation, this orchestration would be separated into services and asynchronous event handling.
