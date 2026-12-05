// SPDX-License-Identifier: MIT
#ifndef WALLET_POINTSTRANSACTION_H
#define WALLET_POINTSTRANSACTION_H

#include <stdint.h>
#include <string>

namespace wallet {

struct PointsTransaction {
    int64_t id;
    int64_t cardId;
    int64_t delta;
    int64_t balanceAfter;
    int64_t createdAt;
    std::string note;
};

} // namespace wallet

#endif // WALLET_POINTSTRANSACTION_H
