#include "ota_manager.hpp"

namespace avidp {

bool OtaManager::downloadPackage(const std::string& version) {
    if (version.empty() || state_ == OtaState::Staged || state_ == OtaState::Installed) {
        state_ = OtaState::Failed;
        return false;
    }

    candidateVersion_ = version;
    state_ = OtaState::Downloaded;
    return true;
}

bool OtaManager::validatePackage(bool packageIntegrityOk) {
    if (state_ != OtaState::Downloaded || !packageIntegrityOk) {
        state_ = OtaState::Failed;
        return false;
    }

    state_ = OtaState::Validated;
    return true;
}

bool OtaManager::stageUpdate() {
    if (state_ != OtaState::Validated) {
        state_ = OtaState::Failed;
        return false;
    }

    state_ = OtaState::Staged;
    return true;
}

bool OtaManager::installUpdate(bool simulatedInstallSuccess) {
    if (state_ != OtaState::Staged) {
        state_ = OtaState::Failed;
        return false;
    }

    if (simulatedInstallSuccess) {
        currentVersion_ = candidateVersion_;
        state_ = OtaState::Installed;
        return true;
    }

    // In a real A/B update design, boot selection would revert to the old slot.
    state_ = OtaState::RolledBack;
    candidateVersion_.clear();
    return false;
}

OtaState OtaManager::state() const {
    return state_;
}

std::string OtaManager::stateText() const {
    switch (state_) {
        case OtaState::Idle: return "IDLE";
        case OtaState::Downloaded: return "DOWNLOADED";
        case OtaState::Validated: return "VALIDATED";
        case OtaState::Staged: return "STAGED";
        case OtaState::Installed: return "INSTALLED";
        case OtaState::RolledBack: return "ROLLED BACK";
        case OtaState::Failed: return "FAILED";
    }
    return "UNKNOWN";
}

std::string OtaManager::currentVersion() const {
    return currentVersion_;
}

} // namespace avidp
