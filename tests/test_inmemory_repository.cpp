#include "CardRepositoryContract.h"
#include "wallet/InMemoryCardRepository.h"

using namespace wallet;

namespace {

CardRepository *createRepository(const Clock &clock)
{
    return new InMemoryCardRepository(clock);
}

} // namespace

TEST_CASE("InMemoryCardRepository satisfies the repository contract")
{
    test::runCardRepositoryContract(&createRepository);
}
