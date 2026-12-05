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

private:
    const Clock &clock;
    int64_t nextId;
    std::vector<Card> cards;
};

} // namespace wallet

#endif // WALLET_INMEMORYCARDREPOSITORY_H
