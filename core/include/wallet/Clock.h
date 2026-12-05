// SPDX-License-Identifier: MIT
#ifndef WALLET_CLOCK_H
#define WALLET_CLOCK_H

#include <stdint.h>

namespace wallet {

class Clock {
public:
    virtual ~Clock() {}
    virtual int64_t nowUnixSeconds() const = 0;
};

class FixedClock : public Clock {
public:
    explicit FixedClock(int64_t now) : now_(now) {}

    virtual int64_t nowUnixSeconds() const { return now_; }
    void setNowUnixSeconds(int64_t now) { now_ = now; }

private:
    int64_t now_;
};

} // namespace wallet

#endif // WALLET_CLOCK_H
