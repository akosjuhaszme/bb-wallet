// SPDX-License-Identifier: MIT
#ifndef WALLET_CARDREPOSITORY_H
#define WALLET_CARDREPOSITORY_H

#include "wallet/Card.h"
#include "wallet/PointsTransaction.h"

#include <stdint.h>
#include <string>
#include <vector>

namespace wallet {

enum CardSort {
    SortByName,
    SortByIssuer,
    SortByMostUsed,
    SortByManual
};

class CardRepository {
public:
    virtual ~CardRepository() {}

    virtual std::vector<Card> list(CardSort sort) const = 0;
    virtual bool get(int64_t id, Card *out) const = 0;
    virtual int64_t add(const Card &card) = 0;
    virtual bool update(const Card &card) = 0;
    virtual bool remove(int64_t id) = 0;
    virtual int count() const = 0;
    virtual bool addPoints(int64_t cardId, int64_t delta, const std::string &note,
                           PointsTransaction *out) = 0;
    virtual std::vector<PointsTransaction> pointsHistory(int64_t cardId) const = 0;
    // Restores history entries from a backup as they are (delta, balanceAfter,
    // createdAt, note), newest first like pointsHistory() returns them. The card
    // balance is not changed. Returns false (and adds nothing) for an unknown card.
    virtual bool restorePointsHistory(int64_t cardId,
                                      const std::vector<PointsTransaction> &newestFirst) = 0;
};

} // namespace wallet

#endif // WALLET_CARDREPOSITORY_H
