#include "doctest.h"
#include "wallet/QrEncoder.h"
#include "../third_party/qrcodegen/qrcodegen.h"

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

void checkMatchesQrCode(const BarcodeMatrix &matrix,
                        const struct qrcodegen_Segment segments[], size_t segmentCount)
{
    uint8_t tempBuffer[qrcodegen_BUFFER_LEN_MAX];
    uint8_t qr[qrcodegen_BUFFER_LEN_MAX];
    REQUIRE(qrcodegen_encodeSegmentsAdvanced(
        segments, segmentCount, qrcodegen_Ecc_MEDIUM, 1, 40,
        qrcodegen_Mask_AUTO, false, tempBuffer, qr));

    const int size = qrcodegen_getSize(qr);
    REQUIRE(matrix.width == size);
    REQUIRE(matrix.height == size);
    bool matches = true;
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x) {
            if (matrix.at(x, y) != qrcodegen_getModule(qr, x, y))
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

    const std::vector<uint8_t> bytes = toBytes("HELLO");
    uint8_t byteBuffer[5];
    const struct qrcodegen_Segment segment =
        qrcodegen_makeBytes(&bytes[0], bytes.size(), byteBuffer);
    checkMatchesQrCode(result.matrix, &segment, 1);
}

TEST_CASE("QR prefixes non-ASCII UTF-8 data with the UTF-8 ECI segment")
{
    const std::string text = "Kávézó törzskártya";
    const EncodeResult result = encodeQr(text);
    REQUIRE(result.ok);

    const std::vector<uint8_t> bytes = toBytes(text);
    uint8_t eciBuffer[3];
    std::vector<uint8_t> byteBuffer(bytes.size());
    struct qrcodegen_Segment segments[2];
    segments[0] = qrcodegen_makeEci(26, eciBuffer);
    segments[1] = qrcodegen_makeBytes(&bytes[0], bytes.size(), &byteBuffer[0]);
    checkMatchesQrCode(result.matrix, segments, 2);
}

TEST_CASE("QR rejects data that exceeds the maximum symbol size")
{
    const EncodeResult result = encodeQr(std::string(3000, 'A'));
    CHECK_FALSE(result.ok);
    CHECK_FALSE(result.error.empty());
}

TEST_CASE("QR rejects data that exceeds the segment buffer limit")
{
    const EncodeResult result = encodeQr(std::string(5000, 'A'));
    CHECK_FALSE(result.ok);
    CHECK_FALSE(result.error.empty());
}
