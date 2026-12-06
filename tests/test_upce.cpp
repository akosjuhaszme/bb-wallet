#include "doctest.h"
#include "wallet/EanEncoder.h"

using namespace wallet;

TEST_CASE("UPC-E encodes its complete module pattern and accepted input lengths")
{
    const EncodeResult full = encodeUpcE("01234565");
    const EncodeResult sevenDigits = encodeUpcE("0123456");
    const EncodeResult sixDigits = encodeUpcE("123456");
    const EncodeResult numberSystem1 = encodeUpcE("1234567");
    CHECK(full.ok);
    CHECK(sevenDigits.ok);
    CHECK(sixDigits.ok);
    CHECK(numberSystem1.ok);
    CHECK(full.matrix.isValid());
    CHECK(full.matrix.width == 51);
    CHECK(full.matrix.height == 1);
    CHECK(full.matrix.quietZone == 9);
    CHECK(full.matrix.humanReadable == "01234565");
    CHECK(rowToBits(full.matrix) ==
          "101011001100100110111101001110101110010101111010101");
    CHECK(rowToBits(sevenDigits.matrix) == rowToBits(full.matrix));
    CHECK(rowToBits(sixDigits.matrix) == rowToBits(full.matrix));
    CHECK(numberSystem1.matrix.humanReadable == "12345670");
    CHECK(rowToBits(numberSystem1.matrix) ==
          "101001001101111010100011011100100001010010001010101");
}

TEST_CASE("UPC-E converts to UPC-A with each expansion rule")
{
    struct Reference {
        const char *upcE;
        const char *upcA;
    };
    const Reference references[] = {
        { "04252614", "042100005264" },
        { "01234505", "012000003455" },
        { "01234531", "012300000451" },
        { "01234543", "012340000053" },
        { "01234558", "012345000058" },
        { "01234565", "012345000065" },
        { "12345670", "123456000070" }
    };

    for (unsigned i = 0; i < sizeof(references) / sizeof(references[0]); ++i) {
        std::string upcA;
        CHECK(upcEToUpcA(references[i].upcE, &upcA));
        CHECK(upcA == references[i].upcA);
    }
}

TEST_CASE("UPC-E rejects invalid values")
{
    const std::string invalid[] = {
        "", "12345", "0123456a", "21234565", "01234564"
    };
    for (unsigned i = 0; i < sizeof(invalid) / sizeof(invalid[0]); ++i) {
        CHECK_FALSE(encodeUpcE(invalid[i]).ok);
        std::string upcA;
        CHECK_FALSE(upcEToUpcA(invalid[i], &upcA));
    }
    std::string upcA;
    CHECK_FALSE(upcEToUpcA("1234567", &upcA));
    CHECK_FALSE(encodeUpcE("2123456").ok);
    CHECK_FALSE(encodeUpcE("21234565").ok);
    CHECK_FALSE(upcEToUpcA("01234565", 0));
}
