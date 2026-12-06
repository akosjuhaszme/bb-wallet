#include "wallet/InMemoryCardRepository.h"

#include <algorithm>
#include <limits>

namespace wallet {
namespace {

int compareAsciiCaseInsensitive(const std::string &left, const std::string &right)
{
    const std::size_t commonLength = left.size() < right.size() ? left.size() : right.size();
    for (std::size_t i = 0; i < commonLength; ++i) {
        unsigned char leftChar = static_cast<unsigned char>(left[i]);
        unsigned char rightChar = static_cast<unsigned char>(right[i]);
        if (leftChar >= 'A' && leftChar <= 'Z')
            leftChar = static_cast<unsigned char>(leftChar + ('a' - 'A'));
        if (rightChar >= 'A' && rightChar <= 'Z')
            rightChar = static_cast<unsigned char>(rightChar + ('a' - 'A'));
        if (leftChar < rightChar)
            return -1;
        if (leftChar > rightChar)
            return 1;
    }

    if (left.size() < right.size())
        return -1;
    if (left.size() > right.size())
        return 1;
    return 0;
}

} // namespace

InMemoryCardRepository::InMemoryCardRepository(const Clock &clock)
    : clock(clock), nextId(1), nextPointsTransactionId(1)
{
}

std::vector<Card> InMemoryCardRepository::list(CardSort sort) const
{
    std::vector<Card> result(cards);
    std::sort(result.begin(), result.end(), [sort](const Card &left, const Card &right) {
        if (sort == SortByName) {
            const int comparison = compareAsciiCaseInsensitive(left.name, right.name);
            if (comparison != 0)
                return comparison < 0;
        } else if (sort == SortByIssuer) {
            const int comparison = compareAsciiCaseInsensitive(left.issuer, right.issuer);
            if (comparison != 0)
                return comparison < 0;
        } else if (sort == SortByMostUsed) {
            if (left.useCount != right.useCount)
                return left.useCount > right.useCount;
        } else {
            if (left.sortOrder != right.sortOrder)
                return left.sortOrder < right.sortOrder;
        }
        return left.id < right.id;
    });
    return result;
}

bool InMemoryCardRepository::get(int64_t id, Card *out) const
{
    if (out == 0)
        return false;

    for (std::size_t i = 0; i < cards.size(); ++i) {
        if (cards[i].id == id) {
            *out = cards[i];
            return true;
        }
    }
    return false;
}

int64_t InMemoryCardRepository::add(const Card &card)
{
    if (nextId <= 0)
        return 0;

    Card storedCard(card);
    storedCard.id = nextId;
    storedCard.createdAt = clock.nowUnixSeconds();
    storedCard.updatedAt = storedCard.createdAt;
    cards.push_back(storedCard);

    const int64_t addedId = nextId;
    if (nextId == std::numeric_limits<int64_t>::max())
        nextId = 0;
    else
        ++nextId;
    return addedId;
}

bool InMemoryCardRepository::update(const Card &card)
{
    if (card.id <= 0)
        return false;

    for (std::size_t i = 0; i < cards.size(); ++i) {
        if (cards[i].id == card.id) {
            Card updatedCard(card);
            updatedCard.createdAt = cards[i].createdAt;
            updatedCard.updatedAt = clock.nowUnixSeconds();
            cards[i] = updatedCard;
            return true;
        }
    }
    return false;
}

bool InMemoryCardRepository::remove(int64_t id)
{
    for (std::vector<Card>::iterator it = cards.begin(); it != cards.end(); ++it) {
        if (it->id == id) {
            cards.erase(it);
            for (std::vector<PointsTransaction>::iterator transaction = pointsTransactions.begin();
                 transaction != pointsTransactions.end();) {
                if (transaction->cardId == id)
                    transaction = pointsTransactions.erase(transaction);
                else
                    ++transaction;
            }
            return true;
        }
    }
    return false;
}

int InMemoryCardRepository::count() const
{
    if (cards.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        return std::numeric_limits<int>::max();
    return static_cast<int>(cards.size());
}

bool InMemoryCardRepository::addPoints(int64_t cardId, int64_t delta, const std::string &note,
                                       PointsTransaction *out)
{
    if (out == 0 || nextPointsTransactionId <= 0)
        return false;

    for (std::size_t i = 0; i < cards.size(); ++i) {
        if (cards[i].id != cardId)
            continue;

        const int64_t balance = cards[i].points;
        if ((delta > 0 && balance > std::numeric_limits<int64_t>::max() - delta) ||
            (delta < 0 && balance < std::numeric_limits<int64_t>::min() - delta))
            return false;

        const int64_t balanceAfter = balance + delta;
        if (balanceAfter < 0)
            return false;

        PointsTransaction transaction;
        transaction.id = nextPointsTransactionId;
        transaction.cardId = cardId;
        transaction.delta = delta;
        transaction.balanceAfter = balanceAfter;
        transaction.createdAt = clock.nowUnixSeconds();
        transaction.note = note;
        pointsTransactions.push_back(transaction);

        cards[i].points = balanceAfter;
        if (nextPointsTransactionId == std::numeric_limits<int64_t>::max())
            nextPointsTransactionId = 0;
        else
            ++nextPointsTransactionId;
        *out = transaction;
        return true;
    }

    return false;
}

std::vector<PointsTransaction> InMemoryCardRepository::pointsHistory(int64_t cardId) const
{
    std::vector<PointsTransaction> history;
    for (std::size_t i = pointsTransactions.size(); i > 0; --i) {
        if (pointsTransactions[i - 1].cardId == cardId)
            history.push_back(pointsTransactions[i - 1]);
    }
    return history;
}

bool InMemoryCardRepository::restorePointsHistory(int64_t cardId,
                                                  const std::vector<PointsTransaction> &newestFirst)
{
    bool known = false;
    for (std::size_t i = 0; i < cards.size() && !known; ++i)
        known = cards[i].id == cardId;
    if (!known)
        return false;
    if ((nextPointsTransactionId <= 0 && !newestFirst.empty()) ||
        static_cast<uint64_t>(std::numeric_limits<int64_t>::max() - nextPointsTransactionId) <
            static_cast<uint64_t>(newestFirst.size()))
        return false;

    for (std::size_t i = newestFirst.size(); i > 0; --i) {
        PointsTransaction transaction = newestFirst[i - 1];
        transaction.id = nextPointsTransactionId++;
        transaction.cardId = cardId;
        pointsTransactions.push_back(transaction);
    }
    return true;
}

} // namespace wallet
