#include "doctest.h"
#include "wallet/QrEncoder.h"

#include <string>

using namespace wallet;

namespace {

void checkFinderPattern(const BarcodeMatrix &matrix, int startX, int startY)
{
    const char *const pattern[] = {
        "1111111",
        "1000001",
        "1011101",
        "1011101",
        "1011101",
        "1000001",
        "1111111"
    };
    for (int y = 0; y < 7; ++y) {
        for (int x = 0; x < 7; ++x)
            CHECK(matrix.at(startX + x, startY + y) == (pattern[y][x] == '1'));
    }
}

} // namespace

TEST_CASE("QR encodes HELLO with version one dimensions and finder patterns")
{
    const EncodeResult result = encodeQr("HELLO");
    REQUIRE(result.ok);
    CHECK(result.matrix.isValid());
    CHECK(result.matrix.width == 21);
    CHECK(result.matrix.height == 21);
    CHECK(result.matrix.quietZone == 4);
    checkFinderPattern(result.matrix, 0, 0);
    checkFinderPattern(result.matrix, 14, 0);
    checkFinderPattern(result.matrix, 0, 14);
}

TEST_CASE("QR rejects data that exceeds the maximum symbol size")
{
    const EncodeResult result = encodeQr(std::string(3000, 'A'));
    CHECK_FALSE(result.ok);
    CHECK_FALSE(result.error.empty());
}
