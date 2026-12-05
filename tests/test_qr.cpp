#include "doctest.h"
#include "wallet/QrEncoder.h"
#include "../third_party/qrcodegen/QrCode.hpp"

#include <string>
#include <vector>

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

void checkMatchesQrCode(const BarcodeMatrix &matrix, const qrcodegen::QrCode &qr)
{
    REQUIRE(matrix.width == qr.getSize());
    REQUIRE(matrix.height == qr.getSize());
    bool matches = true;
    for (int y = 0; y < qr.getSize(); ++y) {
        for (int x = 0; x < qr.getSize(); ++x) {
            if (matrix.at(x, y) != qr.getModule(x, y))
                matches = false;
        }
    }
    CHECK(matches);
}

std::vector<uint8_t> toBytes(const std::string &text)
{
    std::vector<uint8_t> result;
    for (std::string::const_iterator it = text.begin(); it != text.end(); ++it)
        result.push_back(static_cast<uint8_t>(static_cast<unsigned char>(*it)));
    return result;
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

    std::vector<qrcodegen::QrSegment> segments;
    segments.push_back(qrcodegen::QrSegment::makeBytes(toBytes("HELLO")));
    const qrcodegen::QrCode expected = qrcodegen::QrCode::encodeSegments(
        segments, qrcodegen::QrCode::Ecc::MEDIUM, 1, 40, -1, false);
    checkMatchesQrCode(result.matrix, expected);
}

TEST_CASE("QR prefixes non-ASCII UTF-8 data with the UTF-8 ECI segment")
{
    const std::string text = "Kávézó törzskártya";
    const EncodeResult result = encodeQr(text);
    REQUIRE(result.ok);

    std::vector<qrcodegen::QrSegment> segments;
    segments.push_back(qrcodegen::QrSegment::makeEci(26));
    segments.push_back(qrcodegen::QrSegment::makeBytes(toBytes(text)));
    const qrcodegen::QrCode expected = qrcodegen::QrCode::encodeSegments(
        segments, qrcodegen::QrCode::Ecc::MEDIUM, 1, 40, -1, false);
    checkMatchesQrCode(result.matrix, expected);
}

TEST_CASE("QR rejects data that exceeds the maximum symbol size")
{
    const EncodeResult result = encodeQr(std::string(3000, 'A'));
    CHECK_FALSE(result.ok);
    CHECK_FALSE(result.error.empty());
}
