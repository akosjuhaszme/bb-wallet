#include "doctest.h"
#include "loyalty/BarcodeMatrix.h"

using namespace loyalty;

TEST_CASE("BarcodeMatrix validity and bit rendering")
{
    BarcodeMatrix m;
    CHECK_FALSE(m.isValid());
    m.width = 4; m.height = 1;
    m.modules.push_back(true); m.modules.push_back(false);
    m.modules.push_back(true); m.modules.push_back(true);
    CHECK(m.isValid());
    CHECK(rowToBits(m) == "1011");
}
