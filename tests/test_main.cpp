#include "diagnostics.hpp"
#include "ota_manager.hpp"
#include "vehicle.hpp"
#include "watchdog.hpp"

#include <cassert>
#include <iostream>

int main() {
    // Test diagnostic activation when the coolant temperature is too high.
    avidp::Diagnostics diagnostics;
    avidp::VehicleTelemetry telemetry;
    telemetry.coolantTempC = 120.0;
    telemetry.batteryVoltage = 12.4;
    diagnostics.evaluate(telemetry);
    assert(diagnostics.activeCodes().size() == 1);
    assert(diagnostics.activeCodes().front().code == "P0217");

    // Test that the diagnostic is cleared when the temperature returns to normal.
    telemetry.coolantTempC = 90.0;
    diagnostics.evaluate(telemetry);
    assert(!diagnostics.activeCodes().front().active);

    // Test the OTA state machine's successful path.
    avidp::OtaManager ota;
    assert(ota.downloadPackage("2.0.0"));
    assert(ota.validatePackage(true));
    assert(ota.stageUpdate());
    assert(ota.installUpdate(true));
    assert(ota.currentVersion() == "2.0.0");

    // Test watchdog timeout after the configured number of missed heartbeats.
    avidp::Watchdog watchdog(1);
    assert(watchdog.check());   // First miss is still within the allowed limit.
    assert(!watchdog.check());  // Second miss exceeds the limit.
    watchdog.heartbeat();
    assert(watchdog.statusText() == "HEALTHY");

    std::cout << "All platform tests passed.\n";
    return 0;
}
