#include "diagnostics.hpp"

#include <iostream>
#include <algorithm>

namespace avidp {

void Diagnostics::activate(const std::string& code, const std::string& description) {
    const auto it = std::find_if(codes_.begin(), codes_.end(),
        [&code](const DiagnosticTroubleCode& item) { return item.code == code; });

    if (it == codes_.end()) {
        codes_.push_back({code, description, true});
    } else {
        it->active = true;
    }
}

void Diagnostics::clearIfConditionResolved(const std::string& code) {
    const auto it = std::find_if(codes_.begin(), codes_.end(),
        [&code](const DiagnosticTroubleCode& item) { return item.code == code; });

    if (it != codes_.end()) {
        it->active = false;
    }
}

void Diagnostics::evaluate(const VehicleTelemetry& telemetry) {
    // Demonstration thresholds only; real thresholds are vehicle/OEM specific.
    if (telemetry.coolantTempC > 110.0) {
        activate("P0217", "Engine coolant temperature too high");
    } else {
        clearIfConditionResolved("P0217");
    }

    if (telemetry.batteryVoltage < 11.0) {
        activate("BATT_LOW", "Vehicle battery voltage below demo threshold");
    } else {
        clearIfConditionResolved("BATT_LOW");
    }
}

const std::vector<DiagnosticTroubleCode>& Diagnostics::activeCodes() const {
    return codes_;
}

void Diagnostics::printReport() const {
    const auto count = std::count_if(codes_.begin(), codes_.end(),
        [](const DiagnosticTroubleCode& item) { return item.active; });

    if (count == 0) {
        std::cout << "[DIAGNOSTIC] No active faults\n";
        return;
    }

    std::cout << "[DIAGNOSTIC] Active DTC count: " << count << '\n';
    for (const auto& item : codes_) {
        if (item.active) {
            std::cout << "[FAULT] " << item.code << " - " << item.description << '\n';
        }
    }
}

} // namespace avidp
