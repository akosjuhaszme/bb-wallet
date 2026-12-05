// SPDX-License-Identifier: MIT
#ifndef WALLET10_QTCLOCK_H
#define WALLET10_QTCLOCK_H

#include "wallet/Clock.h"
#include <QDateTime>

// System clock for the app (core only sees the Clock port).
class QtClock : public wallet::Clock {
public:
    virtual int64_t nowUnixSeconds() const
    {
        return static_cast<int64_t>(QDateTime::currentDateTime().toTime_t());
    }
};

#endif // WALLET10_QTCLOCK_H
