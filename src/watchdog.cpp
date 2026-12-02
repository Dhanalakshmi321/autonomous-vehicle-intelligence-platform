#include "watchdog.hpp"

namespace avidp {

Watchdog::Watchdog(unsigned int allowedMisses)
    : allowedMisses_(allowedMisses) {}

void Watchdog::heartbeat() {
    // A heartbeat means the monitored software component is responding.
    missed_ = 0;
    healthy_ = true;
}

bool Watchdog::check() {
    ++missed_;
    healthy_ = missed_ <= allowedMisses_;
    return healthy_;
}

unsigned int Watchdog::missedHeartbeats() const {
    return missed_;
}

std::string Watchdog::statusText() const {
    return healthy_ ? "HEALTHY" : "TIMEOUT";
}

} // namespace avidp
