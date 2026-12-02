#ifndef VEHICLE_HPP
#define VEHICLE_HPP

#include <string>

namespace avidp {

// Represents the measurements normally collected from a vehicle network.
struct VehicleTelemetry {
    double speedKph{0.0};
    int engineRpm{0};
    double coolantTempC{90.0};
    double batteryVoltage{12.6};
};

// A simple virtual ECU status. A real ECU would have hardware and network drivers.
enum class EcuStatus {
    Offline,
    Online,
    Degraded
};

class Vehicle {
public:
    Vehicle();

    // Advance the simulation by one cycle and update sensor values.
    void update(std::size_t cycle);

    const VehicleTelemetry& telemetry() const;
    EcuStatus ecuStatus() const;
    std::string ecuStatusText() const;

private:
    VehicleTelemetry telemetry_;
    EcuStatus ecuStatus_;
};

} // namespace avidp

#endif // VEHICLE_HPP
