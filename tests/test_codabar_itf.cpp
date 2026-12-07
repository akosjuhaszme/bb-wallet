// SPDX-License-Identifier: MIT
#include "doctest.h"
#include "wallet/BarcodeFormat.h"
#include "wallet/CardValidator.h"
#include "wallet/CatimaImporter.h"
#include "wallet/CodabarEncoder.h"
#include "wallet/ItfEncoder.h"

using namespace wallet;

// Reference patterns below were decoded back with zbar (CODABAR / I25) when written.

TEST_CASE("Codabar encodes start/stop, data and narrow:wide 1:3")
{
    const EncodeResult r = encodeCodabar("A40156B");
    REQUIRE(r.ok);
    CHECK(r.matrix.isValid());
    CHECK(r.matrix.quietZone == 10);
    CHECK(r.matrix.humanReadable == "40156");
    CHECK(rowToBits(r.matrix) == "101110001000101011101000101010100011101010111000101110101000101000101011101000100010111");

    // Without start/stop the data is wrapped in A...A; lower-case start/stop is accepted.
    CHECK(encodeCodabar("40156").ok);
    CHECK(rowToBits(encodeCodabar("a40156b").matrix) == rowToBits(r.matrix));
    CHECK(encodeCodabar("1$2:3/4.5+6").ok);
}

TEST_CASE("Codabar rejects invalid input")
{
    CHECK_FALSE(encodeCodabar("").ok);
    CHECK_FALSE(encodeCodabar("AB").ok);        // start/stop without data
    CHECK_FALSE(encodeCodabar("C12345").ok);    // start without stop
    CHECK_FALSE(encodeCodabar("12345D").ok);    // stop without start
    CHECK_FALSE(encodeCodabar("A12C45B").ok);   // letter inside the data
    CHECK_FALSE(encodeCodabar("12 34").ok);
    CHECK(isValidCodabar("A123B"));
    CHECK_FALSE(isValidCodabar("X123"));
}

TEST_CASE("ITF encodes digit pairs and pads odd lengths")
{
    const EncodeResult r = encodeItf("1234567890");
    REQUIRE(r.ok);
    CHECK(r.matrix.isValid());
    CHECK(r.matrix.quietZone == 10);
    CHECK(r.matrix.humanReadable == "1234567890");
    CHECK(rowToBits(r.matrix) == "101011101000101011100011101110100010100011101000111000101010001010111000111010111010001110001011101");
    // 4 start + 5 pairs * 18 + 5 stop modules.
    CHECK(r.matrix.width == 4 + 5 * 18 + 5);

    const EncodeResult odd = encodeItf("12345");
    REQUIRE(odd.ok);
    CHECK(odd.matrix.humanReadable == "012345");
    CHECK(rowToBits(odd.matrix) == rowToBits(encodeItf("012345").matrix));
}

TEST_CASE("ITF rejects non-digits")
{
    CHECK_FALSE(encodeItf("").ok);
    CHECK_FALSE(encodeItf("12a4").ok);
    CHECK_FALSE(encodeItf("12 34").ok);
}

TEST_CASE("Codabar and ITF formats: names, validation, Catima mapping")
{
    CHECK(barcodeFormatToString(BarcodeCodabar) == "codabar");
    CHECK(barcodeFormatToString(BarcodeItf) == "itf");
    CHECK(barcodeFormatFromString("codabar") == BarcodeCodabar);
    CHECK(barcodeFormatFromString("itf") == BarcodeItf);
    CHECK(BarcodeCodabar == 9);
    CHECK(BarcodeItf == 10);

    Card card;
    card.name = "Shop";
    card.format = BarcodeCodabar;
    card.number = "a40156b";
    CHECK(validateCard(card).empty());
    card.number = "A40C56B";
    CHECK_FALSE(validateCard(card).empty());

    card.format = BarcodeItf;
    card.number = "1234 5678-90";
    CHECK(validateCard(card).empty());
    card.number = "12AB";
    CHECK_FALSE(validateCard(card).empty());

    const CatimaImportResult imported = importCatimaCsv(
        "title,barcode,barcodeType\nA,A40156B,CODABAR\nB,1234567890,ITF\n");
    REQUIRE(imported.cards.size() == 2);
    CHECK(imported.cards[0].format == BarcodeCodabar);
    CHECK(imported.cards[1].format == BarcodeItf);
    CHECK(imported.warnings.empty());
}
