#ifndef OTA_MANAGER_HPP
#define OTA_MANAGER_HPP

#include <string>

namespace avidp {

enum class OtaState {
    Idle,
    Downloaded,
    Validated,
    Staged,
    Installed,
    RolledBack,
    Failed
};

class OtaManager {
public:
    // Simulate receiving an update package from a remote update service.
    bool downloadPackage(const std::string& version);

    // This demo validation checks basic package metadata only. It is NOT
    // cryptographic signature verification and must not be used in production.
    bool validatePackage(bool packageIntegrityOk);

    bool stageUpdate();
    bool installUpdate(bool simulatedInstallSuccess);

    OtaState state() const;
    std::string stateText() const;
    std::string currentVersion() const;

private:
    OtaState state_{OtaState::Idle};
    std::string currentVersion_{"1.0.0"};
    std::string candidateVersion_;
};

} // namespace avidp

#endif // OTA_MANAGER_HPP
