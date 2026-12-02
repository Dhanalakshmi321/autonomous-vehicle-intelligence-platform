#ifndef WATCHDOG_HPP
#define WATCHDOG_HPP

#include <string>

namespace avidp {

// Software model of a watchdog that expects periodic application heartbeats.
// This does not configure or kick a physical Linux hardware watchdog.
class Watchdog {
public:
    explicit Watchdog(unsigned int allowedMisses = 2);

    void heartbeat();
    bool check();
    unsigned int missedHeartbeats() const;
    std::string statusText() const;

private:
    unsigned int allowedMisses_;
    unsigned int missed_{0};
    bool healthy_{true};
};

} // namespace avidp

#endif // WATCHDOG_HPP
