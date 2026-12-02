#include "diagnostics.hpp"
#include "ota_manager.hpp"
#include "vehicle.hpp"
#include "watchdog.hpp"

#include <cstdlib>
#include <iomanip>
#include <iostream>

namespace {

void printBanner() {
    std::cout << "============================================================\n"
              << " AUTONOMOUS VEHICLE INTELLIGENCE & EMBEDDED DIAGNOSTICS\n"
              << "============================================================\n";
}

void printTelemetry(const avidp::VehicleTelemetry& data) {
    std::cout << std::fixed << std::setprecision(1)
              << "[TELEMETRY] speed=" << data.speedKph << " km/h"
              << " | rpm=" << data.engineRpm
              << " | temp=" << data.coolantTempC << " C"
              << " | battery=" << data.batteryVoltage << " V\n";
}

} // namespace

int main(int argc, char* argv[]) {
    // Default to 12 cycles; allow the user to choose a different run length.
    int cycles = 12;
    if (argc > 1) {
        cycles = std::atoi(argv[1]);
        if (cycles <= 0 || cycles > 1000) {
            std::cerr << "Usage: " << argv[0] << " [cycles: 1..1000]\n";
            return EXIT_FAILURE;
        }
    }

    printBanner();

    avidp::Vehicle vehicle;
    avidp::Diagnostics diagnostics;
    avidp::Watchdog watchdog(2);
    avidp::OtaManager ota;

    std::cout << "[INFO] Starting virtual vehicle...\n";

    // Demonstrate an OTA package lifecycle before monitoring begins.
    ota.downloadPackage("1.1.0");
    ota.validatePackage(true);
    ota.stageUpdate();
    std::cout << "[OTA] Update package validated and staged. State: "
              << ota.stateText() << '\n';

    for (int cycle = 1; cycle <= cycles; ++cycle) {
        std::cout << "\n--- Monitoring cycle " << cycle << " ---\n";

        vehicle.update(static_cast<std::size_t>(cycle));
        printTelemetry(vehicle.telemetry());

        std::cout << "[ECU] Powertrain ECU: " << vehicle.ecuStatusText() << '\n';

        diagnostics.evaluate(vehicle.telemetry());
        diagnostics.printReport();

        // The demo component sends a heartbeat except on cycle 9.
        if (cycle == 9) {
            const bool healthy = watchdog.check();
            std::cout << "[WATCHDOG] Missing heartbeat. Status: "
                      << watchdog.statusText() << " (healthy="
                      << std::boolalpha << healthy << ")\n";
        } else {
            watchdog.heartbeat();
            std::cout << "[WATCHDOG] Heartbeat received. Status: "
                      << watchdog.statusText() << '\n';
        }
    }

    // Finish the staged update successfully to demonstrate the state machine.
    const bool installed = ota.installUpdate(true);
    std::cout << "\n[OTA] Install result: " << (installed ? "SUCCESS" : "FAILURE")
              << " | state=" << ota.stateText()
              << " | current version=" << ota.currentVersion() << '\n';

    std::cout << "\n[INFO] Simulation completed.\n";
    return EXIT_SUCCESS;
}
