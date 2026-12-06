#ifndef WALLET_CARDREPOSITORYCONTRACT_H
#define WALLET_CARDREPOSITORYCONTRACT_H

#include "doctest.h"
#include "wallet/CardRepository.h"
#include "wallet/Clock.h"

#include <memory>
#include <limits>

namespace wallet {
namespace test {

template <typename Factory>
void runCardRepositoryContract(const Factory &factory)
{
    SUBCASE("add and get preserve every card field")
    {
        FixedClock clock(12345);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        card.id = 99;
        card.kind = 2;
        card.name = "Kávézó";
        card.issuer = "Café";
        card.number = "123456789012";
        card.format = BarcodeCode128;
        card.colorArgb = 0xFF123456u;
        card.points = 42;
        card.sortOrder = 7;
        card.useCount = 3;
        card.website = "https://example.test";
        card.notes = "Favorite";
        card.createdAt = 10;
        card.updatedAt = 20;

        const int64_t id = repository->add(card);
        CHECK(id > 0);

        Card actual;
        CHECK(repository->get(id, &actual));
        CHECK(actual.id == id);
        CHECK(actual.kind == card.kind);
        CHECK(actual.name == card.name);
        CHECK(actual.issuer == card.issuer);
        CHECK(actual.number == card.number);
        CHECK(actual.format == card.format);
        CHECK(actual.colorArgb == card.colorArgb);
        CHECK(actual.points == card.points);
        CHECK(actual.sortOrder == card.sortOrder);
        CHECK(actual.useCount == card.useCount);
        CHECK(actual.website == card.website);
        CHECK(actual.notes == card.notes);
        CHECK(actual.createdAt == 12345);
        CHECK(actual.updatedAt == 12345);
    }

    SUBCASE("ids are unique and increasing")
    {
        FixedClock clock(1);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        const int64_t first = repository->add(card);
        const int64_t second = repository->add(card);
        const int64_t third = repository->add(card);
        CHECK(first > 0);
        CHECK(second > first);
        CHECK(third > second);
        CHECK(repository->count() == 3);
    }

    SUBCASE("unknown ids cannot be updated")
    {
        FixedClock clock(1);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        card.id = 100;
        CHECK_FALSE(repository->update(card));
    }

    SUBCASE("remove deletes a card")
    {
        FixedClock clock(1);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        const int64_t id = repository->add(card);
        Card actual;
        CHECK(repository->get(id, &actual));
        CHECK(repository->remove(id));
        CHECK_FALSE(repository->get(id, &actual));
        CHECK_FALSE(repository->remove(id));
        CHECK(repository->count() == 0);
    }

    SUBCASE("timestamps use the clock and updates preserve creation time")
    {
        FixedClock clock(111);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        const int64_t id = repository->add(card);
        clock.setNowUnixSeconds(222);
        CHECK(repository->get(id, &card));
        CHECK(card.createdAt == 111);
        CHECK(card.updatedAt == 111);
        card.name = "Updated";
        card.createdAt = 999;
        card.updatedAt = 999;
        CHECK(repository->update(card));

        Card updated;
        CHECK(repository->get(id, &updated));
        CHECK(updated.createdAt == 111);
        CHECK(updated.updatedAt == 222);
        CHECK(updated.name == "Updated");
    }

    SUBCASE("points changes update the balance and return transactions")
    {
        FixedClock clock(111);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        card.points = 20;
        const int64_t cardId = repository->add(card);
        PointsTransaction earned;
        CHECK(repository->addPoints(cardId, 5, "earned", &earned));
        CHECK(earned.cardId == cardId);
        CHECK(earned.delta == 5);
        CHECK(earned.balanceAfter == 25);
        CHECK(earned.createdAt == 111);
        CHECK(earned.note == "earned");

        clock.setNowUnixSeconds(222);
        PointsTransaction spent;
        CHECK(repository->addPoints(cardId, -7, "spent", &spent));
        CHECK(spent.cardId == cardId);
        CHECK(spent.delta == -7);
        CHECK(spent.balanceAfter == 18);
        CHECK(spent.createdAt == 222);
        CHECK(spent.note == "spent");

        Card updated;
        CHECK(repository->get(cardId, &updated));
        CHECK(updated.points == 18);
    }

    SUBCASE("points history is newest first")
    {
        FixedClock clock(111);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        const int64_t cardId = repository->add(card);
        PointsTransaction first;
        PointsTransaction second;
        CHECK(repository->addPoints(cardId, 10, "first", &first));
        clock.setNowUnixSeconds(111);
        CHECK(repository->addPoints(cardId, 2, "second", &second));

        const std::vector<PointsTransaction> history = repository->pointsHistory(cardId);
        CHECK(history.size() == 2);
        if (history.size() == 2) {
            CHECK(history[0].id == second.id);
            CHECK(history[0].note == "second");
            CHECK(history[1].id == first.id);
            CHECK(history[1].note == "first");
        }
    }

    SUBCASE("points changes reject negative balances and overflow")
    {
        FixedClock clock(1);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        card.points = 3;
        const int64_t cardId = repository->add(card);
        PointsTransaction transaction;
        CHECK_FALSE(repository->addPoints(cardId, -4, "too much", &transaction));

        Card actual;
        CHECK(repository->get(cardId, &actual));
        CHECK(actual.points == 3);
        CHECK(repository->pointsHistory(cardId).empty());

        card.points = std::numeric_limits<int64_t>::max();
        const int64_t maxBalanceCardId = repository->add(card);
        CHECK_FALSE(repository->addPoints(maxBalanceCardId, 1, "overflow", &transaction));
        CHECK(repository->get(maxBalanceCardId, &actual));
        CHECK(actual.points == std::numeric_limits<int64_t>::max());
        CHECK(repository->pointsHistory(maxBalanceCardId).empty());
    }

    SUBCASE("unknown cards cannot receive points")
    {
        FixedClock clock(1);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        PointsTransaction transaction;
        CHECK_FALSE(repository->addPoints(999, 1, "unknown", &transaction));
        CHECK(repository->pointsHistory(999).empty());
    }

    SUBCASE("removing a card removes its points history")
    {
        FixedClock clock(1);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        const int64_t cardId = repository->add(card);
        PointsTransaction transaction;
        CHECK(repository->addPoints(cardId, 1, "earned", &transaction));
        CHECK(repository->pointsHistory(cardId).size() == 1);
        CHECK(repository->remove(cardId));
        CHECK(repository->pointsHistory(cardId).empty());
    }

    SUBCASE("restorePointsHistory keeps entries, order and balance")
    {
        FixedClock clock(500);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        card.points = 12;
        const int64_t cardId = repository->add(card);

        std::vector<PointsTransaction> newestFirst(2);
        newestFirst[0].id = 77;
        newestFirst[0].cardId = 99;
        newestFirst[0].delta = -3;
        newestFirst[0].balanceAfter = 12;
        newestFirst[0].createdAt = 200;
        newestFirst[0].note = "spent";
        newestFirst[1].id = 78;
        newestFirst[1].cardId = 99;
        newestFirst[1].delta = 15;
        newestFirst[1].balanceAfter = 15;
        newestFirst[1].createdAt = 100;
        newestFirst[1].note = "earned";

        CHECK(repository->restorePointsHistory(cardId, newestFirst));
        const std::vector<PointsTransaction> history = repository->pointsHistory(cardId);
        REQUIRE(history.size() == 2);
        CHECK(history[0].cardId == cardId);
        CHECK(history[0].delta == -3);
        CHECK(history[0].balanceAfter == 12);
        CHECK(history[0].createdAt == 200);
        CHECK(history[0].note == "spent");
        CHECK(history[1].delta == 15);
        CHECK(history[1].createdAt == 100);
        CHECK(history[1].note == "earned");
        CHECK(history[0].id != history[1].id);

        Card stored;
        CHECK(repository->get(cardId, &stored));
        CHECK(stored.points == 12);

        // New transactions land on top of the restored ones.
        PointsTransaction next;
        CHECK(repository->addPoints(cardId, 1, "later", &next));
        const std::vector<PointsTransaction> after = repository->pointsHistory(cardId);
        REQUIRE(after.size() == 3);
        CHECK(after[0].note == "later");
        CHECK(after[1].note == "spent");

        CHECK_FALSE(repository->restorePointsHistory(cardId + 1000, newestFirst));
        CHECK(repository->pointsHistory(cardId + 1000).empty());
        CHECK(repository->restorePointsHistory(cardId, std::vector<PointsTransaction>()));
        CHECK(repository->pointsHistory(cardId).size() == 3);
    }

    SUBCASE("list supports every sort order with deterministic ties")
    {
        FixedClock clock(1);
        std::unique_ptr<CardRepository> repository(factory(clock));
        CHECK(repository.get() != 0);
        if (!repository.get())
            return;

        Card card;
        card.name = "beta";
        card.issuer = "Zed";
        card.useCount = 2;
        card.sortOrder = 20;
        const int64_t first = repository->add(card);

        card.name = "Alpha";
        card.issuer = "alpha";
        card.useCount = 9;
        card.sortOrder = 30;
        const int64_t second = repository->add(card);

        card.name = "alpha";
        card.issuer = "ALPHA";
        card.useCount = 9;
        card.sortOrder = 10;
        const int64_t third = repository->add(card);

        card.name = "Beta";
        card.issuer = "alpha";
        card.useCount = 1;
        card.sortOrder = 10;
        const int64_t fourth = repository->add(card);

        const std::vector<Card> byName = repository->list(SortByName);
        CHECK(byName.size() == 4);
        if (byName.size() == 4) {
            CHECK(byName[0].id == second);
            CHECK(byName[1].id == third);
            CHECK(byName[2].id == first);
            CHECK(byName[3].id == fourth);
        }

        const std::vector<Card> byIssuer = repository->list(SortByIssuer);
        CHECK(byIssuer.size() == 4);
        if (byIssuer.size() == 4) {
            CHECK(byIssuer[0].id == second);
            CHECK(byIssuer[1].id == third);
            CHECK(byIssuer[2].id == fourth);
            CHECK(byIssuer[3].id == first);
        }

        const std::vector<Card> byMostUsed = repository->list(SortByMostUsed);
        CHECK(byMostUsed.size() == 4);
        if (byMostUsed.size() == 4) {
            CHECK(byMostUsed[0].id == second);
            CHECK(byMostUsed[1].id == third);
            CHECK(byMostUsed[2].id == first);
            CHECK(byMostUsed[3].id == fourth);
        }

        const std::vector<Card> byManual = repository->list(SortByManual);
        CHECK(byManual.size() == 4);
        if (byManual.size() == 4) {
            CHECK(byManual[0].id == third);
            CHECK(byManual[1].id == fourth);
            CHECK(byManual[2].id == first);
            CHECK(byManual[3].id == second);
        }
    }
}

} // namespace test
} // namespace wallet

#endif // WALLET_CARDREPOSITORYCONTRACT_H
