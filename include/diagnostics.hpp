#ifndef DIAGNOSTICS_HPP
#define DIAGNOSTICS_HPP

#include "vehicle.hpp"

#include <string>
#include <vector>

namespace avidp {

struct DiagnosticTroubleCode {
    std::string code;
    std::string description;
    bool active{true};
};

class Diagnostics {
public:
    // Inspect the latest telemetry and update the active diagnostic list.
    void evaluate(const VehicleTelemetry& telemetry);

    const std::vector<DiagnosticTroubleCode>& activeCodes() const;
    void printReport() const;

private:
    std::vector<DiagnosticTroubleCode> codes_;

    // Add a code only once, avoiding duplicate entries on every cycle.
    void activate(const std::string& code, const std::string& description);
    void clearIfConditionResolved(const std::string& code);
};

} // namespace avidp

#endif // DIAGNOSTICS_HPP
