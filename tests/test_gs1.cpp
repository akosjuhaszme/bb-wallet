#include "doctest.h"
#include "wallet/Gs1.h"

using namespace wallet;

TEST_CASE("GS1 mod-10 check digits")
{
    CHECK(gs1CheckDigit("400638133393") == 1);
    CHECK(gs1CheckDigit("9638507") == 4);
    CHECK(gs1CheckDigit("40063813339a") == -1);
    CHECK(gs1HasValidCheckDigit("9780306406157"));
    CHECK(gs1HasValidCheckDigit("036000291452"));
    CHECK_FALSE(gs1HasValidCheckDigit("9780306406158"));
    CHECK_FALSE(gs1HasValidCheckDigit(""));
}
