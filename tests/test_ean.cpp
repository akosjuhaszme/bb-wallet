#include "doctest.h"
#include "wallet/EanEncoder.h"

using namespace wallet;

TEST_CASE("EAN-13 encodes the complete module pattern")
{
    const EncodeResult result = encodeEan13("4006381333931");
    const EncodeResult dataOnly = encodeEan13("400638133393");
    CHECK(result.ok);
    CHECK(dataOnly.ok);
    CHECK(result.matrix.isValid());
    CHECK(result.matrix.width == 95);
    CHECK(result.matrix.height == 1);
    CHECK(result.matrix.quietZone == 11);
    CHECK(result.matrix.humanReadable == "4006381333931");
    CHECK(dataOnly.matrix.humanReadable == "4006381333931");
    CHECK(rowToBits(result.matrix) ==
          "10100011010100111010111101111010001001011001101010100001010000101000010111010010000101100110101");
    CHECK(rowToBits(dataOnly.matrix) == rowToBits(result.matrix));
}

TEST_CASE("EAN-8 encodes the complete module pattern")
{
    const EncodeResult result = encodeEan8("96385074");
    const EncodeResult dataOnly = encodeEan8("9638507");
    CHECK(result.ok);
    CHECK(dataOnly.ok);
    CHECK(result.matrix.isValid());
    CHECK(result.matrix.width == 67);
    CHECK(result.matrix.height == 1);
    CHECK(result.matrix.quietZone == 7);
    CHECK(result.matrix.humanReadable == "96385074");
    CHECK(dataOnly.matrix.humanReadable == "96385074");
    CHECK(rowToBits(result.matrix) ==
          "1010001011010111101111010110111010101001110111001010001001011100101");
    CHECK(rowToBits(dataOnly.matrix) == rowToBits(result.matrix));
}

TEST_CASE("UPC-A encodes the complete module pattern")
{
    const EncodeResult result = encodeUpcA("036000291452");
    const EncodeResult dataOnly = encodeUpcA("03600029145");
    CHECK(result.ok);
    CHECK(dataOnly.ok);
    CHECK(result.matrix.isValid());
    CHECK(result.matrix.width == 95);
    CHECK(result.matrix.height == 1);
    CHECK(result.matrix.quietZone == 9);
    CHECK(result.matrix.humanReadable == "036000291452");
    CHECK(dataOnly.matrix.humanReadable == "036000291452");
    CHECK(rowToBits(result.matrix) ==
          "10100011010111101010111100011010001101000110101010110110011101001100110101110010011101101100101");
    CHECK(rowToBits(dataOnly.matrix) == rowToBits(result.matrix));
}

TEST_CASE("EAN and UPC encoders reject invalid input")
{
    typedef EncodeResult (*Encoder)(const std::string &);
    const Encoder encoders[] = { encodeEan13, encodeEan8, encodeUpcA };
    const std::string wrongCheckDigits[] = {
        "4006381333932", "96385075", "036000291453"
    };
    const std::string letters[] = { "40063813339a", "9638507a", "03600029145a" };
    const std::string wrongLengths[] = { "12345678901", "123456", "1234567890" };

    for (unsigned i = 0; i < sizeof(encoders) / sizeof(encoders[0]); ++i) {
        CHECK_FALSE(encoders[i](wrongCheckDigits[i]).ok);
        CHECK_FALSE(encoders[i](letters[i]).ok);
        CHECK_FALSE(encoders[i](wrongLengths[i]).ok);
        CHECK_FALSE(encoders[i]("").ok);
    }

    const EncodeResult badCheckDigit = encodeEan13("4006381333932");
    CHECK_FALSE(badCheckDigit.ok);
    CHECK_FALSE(badCheckDigit.error.empty());
}
