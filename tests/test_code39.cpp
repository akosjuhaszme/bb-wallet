#include "doctest.h"
#include "wallet/Code39Encoder.h"

using namespace wallet;

namespace {

struct Code39TestPattern {
    char character;
    const char *pattern;
};

const Code39TestPattern kPatterns[] = {
    {'0', "nnnwwnwnn"}, {'1', "wnnwnnnnw"}, {'2', "nnwwnnnnw"},
    {'3', "wnwwnnnnn"}, {'4', "nnnwwnnnw"}, {'5', "wnnwwnnnn"},
    {'6', "nnwwwnnnn"}, {'7', "nnnwnnwnw"}, {'8', "wnnwnnwnn"},
    {'9', "nnwwnnwnn"}, {'A', "wnnnnwnnw"}, {'B', "nnwnnwnnw"},
    {'C', "wnwnnwnnn"}, {'D', "nnnnwwnnw"}, {'E', "wnnnwwnnn"},
    {'F', "nnwnwwnnn"}, {'G', "nnnnnwwnw"}, {'H', "wnnnnwwnn"},
    {'I', "nnwnnwwnn"}, {'J', "nnnnwwwnn"}, {'K', "wnnnnnnww"},
    {'L', "nnwnnnnww"}, {'M', "wnwnnnnwn"}, {'N', "nnnnwnnww"},
    {'O', "wnnnwnnwn"}, {'P', "nnwnwnnwn"}, {'Q', "nnnnnnwww"},
    {'R', "wnnnnnwwn"}, {'S', "nnwnnnwwn"}, {'T', "nnnnwnwwn"},
    {'U', "wwnnnnnnw"}, {'V', "nwwnnnnnw"}, {'W', "wwwnnnnnn"},
    {'X', "nwnnwnnnw"}, {'Y', "wwnnwnnnn"}, {'Z', "nwwnwnnnn"},
    {'-', "nwnnnnwnw"}, {'.', "wwnnnnwnn"}, {' ', "nwwnnnwnn"},
    {'$', "nwnwnwnnn"}, {'/', "nwnwnnnwn"}, {'+', "nwnnnwnwn"},
    {'%', "nnnwnwnwn"}, {'*', "nwnnwnwnn"}
};

const int kPatternCount = sizeof(kPatterns) / sizeof(kPatterns[0]);

const char *patternFor(char character)
{
    for (int i = 0; i < kPatternCount; ++i) {
        if (kPatterns[i].character == character)
            return kPatterns[i].pattern;
    }
    return "";
}

std::string expectedPattern(const std::string &data)
{
    const std::string symbols = "*" + data + "*";
    std::string bits;
    for (std::size_t symbol = 0; symbol < symbols.size(); ++symbol) {
        const char *pattern = patternFor(symbols[symbol]);
        for (int element = 0; element < 9; ++element) {
            const char module = (element % 2 == 0) ? '1' : '0';
            const int width = pattern[element] == 'w' ? 3 : 1;
            bits.append(width, module);
        }
        if (symbol + 1 < symbols.size())
            bits += '0';
    }
    return bits;
}

} // namespace

TEST_CASE("Code 39 encodes complete module patterns")
{
    EncodeResult a1 = encodeCode39("A1");
    REQUIRE(a1.ok);
    CHECK(rowToBits(a1.matrix) == expectedPattern("A1"));
    CHECK(a1.matrix.width == static_cast<int>(expectedPattern("A1").size()));
    CHECK(a1.matrix.height == 1);
    CHECK(a1.matrix.quietZone == 10);
    CHECK(a1.matrix.humanReadable == "A1");

    EncodeResult code39 = encodeCode39("CODE 39");
    REQUIRE(code39.ok);
    CHECK(rowToBits(code39.matrix) == expectedPattern("CODE 39"));
}

TEST_CASE("Code 39 checksum and input validation")
{
    EncodeResult checksum = encodeCode39("CODE39", true);
    REQUIRE(checksum.ok);
    CHECK(checksum.matrix.humanReadable == "CODE39W");
    CHECK(rowToBits(checksum.matrix) == expectedPattern("CODE39W"));

    EncodeResult lowerCase = encodeCode39("code 39");
    REQUIRE(lowerCase.ok);
    CHECK(lowerCase.matrix.humanReadable == "CODE 39");
    CHECK(rowToBits(lowerCase.matrix) == expectedPattern("CODE 39"));

    CHECK_FALSE(encodeCode39("CODE*39").ok);
    CHECK_FALSE(encodeCode39("CODE?39").ok);
    CHECK_FALSE(encodeCode39("").ok);
}
