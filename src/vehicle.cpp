#include "vehicle.hpp"

#include <cstddef>

namespace avidp {

Vehicle::Vehicle() : ecuStatus_(EcuStatus::Online) {}

void Vehicle::update(std::size_t cycle) {
    // Deterministic values make the demo repeatable and easy to debug.
    telemetry_.speedKph = 35.0 + static_cast<double>((cycle * 7U) % 65U);
    telemetry_.engineRpm = 1200 + static_cast<int>((cycle * 130U) % 2200U);
    telemetry_.coolantTempC = 88.0 + static_cast<double>((cycle * 3U) % 18U);
    telemetry_.batteryVoltage = 12.6 - static_cast<double>(cycle % 5U) * 0.08;

    // Inject a temperature fault during selected cycles for demonstration.
    if (cycle == 5U || cycle == 6U) {
        telemetry_.coolantTempC = 118.0;
    }

    // Simulate a low battery event later in the run.
    if (cycle == 10U) {
        telemetry_.batteryVoltage = 10.7;
    }

    // Simulate a degraded ECU for one cycle.
    ecuStatus_ = (cycle == 8U) ? EcuStatus::Degraded : EcuStatus::Online;
}

const VehicleTelemetry& Vehicle::telemetry() const {
    return telemetry_;
}

EcuStatus Vehicle::ecuStatus() const {
    return ecuStatus_;
}

std::string Vehicle::ecuStatusText() const {
    switch (ecuStatus_) {
        case EcuStatus::Online: return "ONLINE";
        case EcuStatus::Offline: return "OFFLINE";
        case EcuStatus::Degraded: return "DEGRADED";
    }
    return "UNKNOWN";
}

} // namespace avidp
