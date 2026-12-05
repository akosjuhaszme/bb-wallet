// SPDX-License-Identifier: MIT
#include "doctest.h"
#include "wallet/Backup.h"

using namespace wallet;

TEST_CASE("Backup: round trip with accented characters and escapes")
{
    std::vector<Card> originalCards;

    Card c1;
    c1.id = 123; // ID should not be preserved
    c1.kind = 1;
    c1.name = "Árvíztűrő tükörfúrógép";
    c1.issuer = "Magyar Cég Zrt.";
    c1.number = "9876543210";
    c1.format = BarcodeEan13;
    c1.colorArgb = 0xFF1E88E5u;
    c1.points = 9007199254740993LL;
    c1.sortOrder = 2;
    c1.useCount = 5;
    c1.website = "https://example.com/árvíz";
    c1.notes = "Line 1\nLine 2\twith \"quotes\" and \\backslash\\";
    c1.createdAt = 1700000000LL;
    c1.updatedAt = 1700001000LL;
    originalCards.push_back(c1);

    Card c2;
    c2.id = 456;
    c2.kind = 1;
    c2.name = "Emoji Coffee ☕ Card";
    c2.issuer = "Cafe";
    c2.number = "CARD-001";
    c2.format = BarcodeQr;
    c2.colorArgb = 0xAA00FF22u;
    c2.points = -5LL;
    c2.sortOrder = 0;
    c2.useCount = 0;
    c2.website = "";
    c2.notes = "Special notes \b \f \r";
    c2.createdAt = 1600000000LL;
    c2.updatedAt = 1600000000LL;
    originalCards.push_back(c2);

    int64_t exportedAt = 1764961200LL;
    std::string json = BackupWriter::write(originalCards, exportedAt);

    CHECK(json.find("\"format\":\"bb-wallet-backup\"") != std::string::npos);
    CHECK(json.find("\"version\":1") != std::string::npos);
    CHECK(json.find("\"exportedAt\":1764961200") != std::string::npos);
    CHECK(json.find("\"id\"") == std::string::npos); // ID must not be exported
    CHECK(json.find("#ff1e88e5") != std::string::npos);
    CHECK(json.find("#aa00ff22") != std::string::npos);

    BackupReadResult res = BackupReader::read(json);
    CHECK(res.ok);
    CHECK(res.error.empty());
    CHECK(res.version == 1);
    CHECK(res.cards.size() == 2);

    if (res.cards.size() < 2) {
        return;
    }

    // Card 1 checks
    const Card &r1 = res.cards[0];
    CHECK(r1.id == 0); // Restore assigns 0 / new ID
    CHECK(r1.kind == c1.kind);
    CHECK(r1.name == c1.name);
    CHECK(r1.issuer == c1.issuer);
    CHECK(r1.number == c1.number);
    CHECK(r1.format == c1.format);
    CHECK(r1.colorArgb == c1.colorArgb);
    CHECK(r1.points == c1.points);
    CHECK(r1.sortOrder == c1.sortOrder);
    CHECK(r1.useCount == c1.useCount);
    CHECK(r1.website == c1.website);
    CHECK(r1.notes == c1.notes);
    CHECK(r1.createdAt == c1.createdAt);
    CHECK(r1.updatedAt == c1.updatedAt);

    // Card 2 checks
    const Card &r2 = res.cards[1];
    CHECK(r2.id == 0);
    CHECK(r2.kind == c2.kind);
    CHECK(r2.name == c2.name);
    CHECK(r2.issuer == c2.issuer);
    CHECK(r2.number == c2.number);
    CHECK(r2.format == c2.format);
    CHECK(r2.colorArgb == c2.colorArgb);
    CHECK(r2.points == -5LL);
    CHECK(r2.sortOrder == c2.sortOrder);
    CHECK(r2.useCount == c2.useCount);
    CHECK(r2.website == c2.website);
    CHECK(r2.notes == c2.notes);
    CHECK(r2.createdAt == c2.createdAt);
    CHECK(r2.updatedAt == c2.updatedAt);
}

TEST_CASE("Backup: reading surrogate pairs for emoji")
{
    // Unicode U+1F600 (GRINNING FACE) encoded as surrogate pair: \uD83D\uDE00
    std::string json = "{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"name\":\"Grinning \\uD83D\\uDE00 Face\"}]}";
    BackupReadResult res = readBackup(json);
    CHECK(res.ok);
    CHECK(res.cards.size() == 1);
    if (!res.cards.empty()) {
        CHECK(res.cards[0].name == "Grinning \xF0\x9F\x98\x80 Face");
    }
}

TEST_CASE("Backup: 64-bit extremes, BMP escapes, control characters")
{
    std::vector<Card> cards;
    Card c;
    c.points = -9223372036854775807LL - 1;
    c.createdAt = 9223372036854775807LL;
    c.notes = std::string("ctl\x01" "end");
    cards.push_back(c);

    std::string json = writeBackup(cards, -1);
    CHECK(json.find("\"exportedAt\":-1") != std::string::npos);
    CHECK(json.find("\"points\":-9223372036854775808") != std::string::npos);
    CHECK(json.find("ctl\\u0001end") != std::string::npos);

    BackupReadResult res = readBackup(json);
    REQUIRE(res.ok);
    REQUIRE(res.cards.size() == 1);
    CHECK(res.cards[0].points == c.points);
    CHECK(res.cards[0].createdAt == c.createdAt);
    CHECK(res.cards[0].notes == c.notes);

    // á (2-byte UTF-8), € (3-byte), escaped slash
    BackupReadResult res2 = readBackup(
        "{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"name\":\"\\u00e1 \\u20AC \\/\"}]}");
    REQUIRE(res2.ok);
    REQUIRE(res2.cards.size() == 1);
    CHECK(res2.cards[0].name == "\xC3\xA1 \xE2\x82\xAC /");
}

TEST_CASE("Backup: null optional fields keep defaults, odd values warn")
{
    BackupReadResult res = readBackup(
        "{\"format\":\"bb-wallet-backup\",\"version\":1,\"exportedAt\":1,\"unknownNum\":1.5e300,"
        "\"cards\":[{\"name\":\"N\",\"website\":null,\"points\":null,"
        "\"format\":\"maxicode\",\"color\":\"not-a-colour\"}]}");
    REQUIRE(res.ok);
    REQUIRE(res.cards.size() == 1);
    Card defaults;
    CHECK(res.cards[0].website == defaults.website);
    CHECK(res.cards[0].points == defaults.points);
    CHECK(res.cards[0].format == BarcodeUnknown);
    CHECK(res.cards[0].colorArgb == defaults.colorArgb);
    CHECK(res.warnings.size() == 2);
}

TEST_CASE("Backup: rejection of invalid format or versions")
{
    {
        std::string json = "{\"format\":\"unknown-wallet-backup\",\"version\":1,\"cards\":[]}";
        BackupReadResult res = readBackup(json);
        CHECK(!res.ok);
        CHECK(!res.error.empty());
    }
    {
        std::string json = "{\"version\":1,\"cards\":[]}";
        BackupReadResult res = readBackup(json);
        CHECK(!res.ok);
    }
    {
        std::string json = "{\"format\":\"bb-wallet-backup\",\"version\":2,\"cards\":[]}";
        BackupReadResult res = readBackup(json);
        CHECK(!res.ok);
        CHECK(res.error.find("Unsupported") != std::string::npos);
    }
    {
        std::string json = "{\"format\":\"bb-wallet-backup\",\"version\":0,\"cards\":[]}";
        BackupReadResult res = readBackup(json);
        CHECK(!res.ok);
    }
    {
        std::string json = "{\"format\":\"bb-wallet-backup\",\"version\":-1,\"cards\":[]}";
        BackupReadResult res = readBackup(json);
        CHECK(!res.ok);
    }
}

TEST_CASE("Backup: unknown keys forward compatibility and default fields")
{
    std::string json =
        "{\"format\":\"bb-wallet-backup\",\"version\":1,"
        "\"customRootField\":{\"nested\":[1,2,{\"deep\":\"value\"}]},"
        "\"cards\":[{"
        "  \"name\":\"Simple Card\","
        "  \"futureField\":\"something\","
        "  \"futureObject\":{\"a\":123,\"b\":[true,false,null]},"
        "  \"futureArray\":[1,2,3]"
        "}]}";

    BackupReadResult res = readBackup(json);
    CHECK(res.ok);
    CHECK(res.cards.size() == 1);
    if (res.cards.empty()) {
        return;
    }

    const Card &card = res.cards[0];
    CHECK(card.name == "Simple Card");
    Card defaultCard;
    CHECK(card.issuer == defaultCard.issuer);
    CHECK(card.number == defaultCard.number);
    CHECK(card.format == defaultCard.format);
    CHECK(card.colorArgb == defaultCard.colorArgb);
    CHECK(card.points == defaultCard.points);
    CHECK(card.sortOrder == defaultCard.sortOrder);
    CHECK(card.useCount == defaultCard.useCount);
    CHECK(card.website == defaultCard.website);
    CHECK(card.notes == defaultCard.notes);
}

TEST_CASE("Backup: malformed JSON inputs return ok=false")
{
    {
        BackupReadResult res = readBackup("");
        CHECK(!res.ok);
    }
    {
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1");
        CHECK(!res.ok);
    }
    {
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\" \"version\":1,\"cards\":[]}");
        CHECK(!res.ok);
    }
    {
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"name\":\"\\x\"}]}");
        CHECK(!res.ok);
    }
    {
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"name\":\"\\uD83D\"}]}");
        CHECK(!res.ok);
    }
    {
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"name\":\"\\uDE00\"}]}");
        CHECK(!res.ok);
    }
    {
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[]} trailing text");
        CHECK(!res.ok);
    }
    {
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"name\":\"abc");
        CHECK(!res.ok);
    }
    {
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"name\":\"\\u12\"}]}");
        CHECK(!res.ok);
    }
    {
        // Fractional value in an integer field is rejected, not truncated
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"points\":1.5}]}");
        CHECK(!res.ok);
    }
    {
        // int field out of range
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"sortOrder\":4294967296}]}");
        CHECK(!res.ok);
    }
    {
        // Excessive nesting in an unknown key fails cleanly instead of recursing without bound
        std::string deep = "{\"format\":\"bb-wallet-backup\",\"version\":1,\"x\":";
        deep += std::string(1000, '[');
        deep += std::string(1000, ']');
        deep += ",\"cards\":[]}";
        BackupReadResult res = readBackup(deep);
        CHECK(!res.ok);
    }
    {
        // Number larger than INT64_MAX: 9223372036854775808 (positive)
        BackupReadResult res = readBackup("{\"format\":\"bb-wallet-backup\",\"version\":1,\"cards\":[{\"points\":9223372036854775808}]}");
        CHECK(!res.ok);
    }
}
