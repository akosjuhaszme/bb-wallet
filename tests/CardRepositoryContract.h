#ifndef WALLET_CARDREPOSITORYCONTRACT_H
#define WALLET_CARDREPOSITORYCONTRACT_H

#include "doctest.h"
#include "wallet/CardRepository.h"
#include "wallet/Clock.h"

#include <memory>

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
