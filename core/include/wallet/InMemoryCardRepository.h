// SPDX-License-Identifier: MIT
#ifndef WALLET_INMEMORYCARDREPOSITORY_H
#define WALLET_INMEMORYCARDREPOSITORY_H

#include "wallet/CardRepository.h"
#include "wallet/Clock.h"

#include <vector>

namespace wallet {

class InMemoryCardRepository : public CardRepository {
public:
    explicit InMemoryCardRepository(const Clock &clock);

    virtual std::vector<Card> list(CardSort sort) const;
    virtual bool get(int64_t id, Card *out) const;
    virtual int64_t add(const Card &card);
    virtual bool update(const Card &card);
    virtual bool remove(int64_t id);
    virtual int count() const;
    virtual bool addPoints(int64_t cardId, int64_t delta, const std::string &note,
                           PointsTransaction *out);
    virtual std::vector<PointsTransaction> pointsHistory(int64_t cardId) const;
    virtual bool restorePointsHistory(int64_t cardId,
                                      const std::vector<PointsTransaction> &newestFirst);

private:
    const Clock &clock;
    int64_t nextId;
    int64_t nextPointsTransactionId;
    std::vector<Card> cards;
    std::vector<PointsTransaction> pointsTransactions;
};

} // namespace wallet

#endif // WALLET_INMEMORYCARDREPOSITORY_H
