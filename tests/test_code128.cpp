#include "doctest.h"
#include "wallet/Code128Encoder.h"

#include <string>
#include <vector>

using namespace wallet;

namespace {

const char *const patterns[] = {
    "212222", "222122", "222221", "121223", "121322", "131222", "122213", "122312",
    "132212", "221213", "221312", "231212", "112232", "122132", "122231", "113222",
    "123122", "123221", "223211", "221132", "221231", "213212", "223112", "312131",
    "311222", "321122", "321221", "312212", "322112", "322211", "212123", "212321",
    "232121", "111323", "131123", "131321", "112313", "132113", "132311", "211313",
    "231113", "231311", "112133", "112331", "132131", "113123", "113321", "133121",
    "313121", "211331", "231131", "213113", "213311", "213131", "311123", "311321",
    "331121", "312113", "312311", "332111", "314111", "221411", "431111", "111224",
    "111422", "121124", "121421", "141122", "141221", "112214", "112412", "122114",
    "122411", "142112", "142211", "241211", "221114", "413111", "241112", "134111",
    "111242", "121142", "121241", "114212", "124112", "124211", "411212", "421112",
    "421211", "212141", "214121", "412121", "111143", "111341", "131141", "114113",
    "114311", "411113", "411311", "113141", "114131", "311141", "411131", "211412",
    "211214", "211232", "2331112"
};

std::string expectedPattern(const std::vector<int> &codewords)
{
    std::string bits;
    for (std::size_t i = 0; i < codewords.size(); ++i) {
        const char *pattern = patterns[codewords[i]];
        bool bar = true;
        for (const char *width = pattern; *width != '\0'; ++width) {
            const int count = *width - '0';
            bits.append(static_cast<std::size_t>(count), bar ? '1' : '0');
            bar = !bar;
        }
    }
    return bits;
}

int checksum(const std::vector<int> &codewords)
{
    int sum = codewords[0];
    for (std::size_t i = 1; i < codewords.size(); ++i)
        sum += codewords[i] * static_cast<int>(i);
    return sum % 103;
}

std::vector<int> withChecksumAndStop(const std::vector<int> &dataCodewords)
{
    std::vector<int> complete = dataCodewords;
    complete.push_back(checksum(dataCodewords));
    complete.push_back(106);
    return complete;
}

void checkPattern(const std::string &data, const std::vector<int> &codewords)
{
    const EncodeResult result = encodeCode128(data);
    REQUIRE(result.ok);
    CHECK(result.matrix.isValid());
    CHECK(rowToBits(result.matrix) == expectedPattern(withChecksumAndStop(codewords)));
    CHECK(result.matrix.humanReadable == data);
    CHECK(result.matrix.height == 1);
    CHECK(result.matrix.quietZone == 10);
}

} // namespace

TEST_CASE("Code 128 encodes complete module patterns with automatic B/C switching")
{
    checkPattern("HI345678", std::vector<int>{104, 40, 41, 99, 34, 56, 78});
    checkPattern("1234", std::vector<int>{105, 12, 34});
    checkPattern("12345", std::vector<int>{105, 12, 34, 100, 21});
    checkPattern("ABC-123", std::vector<int>{104, 33, 34, 35, 13, 17, 18, 19});
    checkPattern("A1234567Z", std::vector<int>{104, 33, 17, 99, 23, 45, 67, 100, 58});
}

TEST_CASE("Code 128 uses the shortest even digit-only symbol")
{
    const EncodeResult result = encodeCode128("0123456789");
    REQUIRE(result.ok);
    CHECK(result.matrix.width == 90);
    CHECK(rowToBits(result.matrix) ==
          expectedPattern(withChecksumAndStop(std::vector<int>{105, 1, 23, 45, 67, 89})));
}

TEST_CASE("Code 128 rejects unsupported input")
{
    CHECK_FALSE(encodeCode128("").ok);
    CHECK_FALSE(encodeCode128(std::string("\xc3\xa9")).ok);
    CHECK_FALSE(encodeCode128(std::string(81, 'A')).ok);
    CHECK_FALSE(encodeCode128(std::string(1, '\x1f')).ok);
    CHECK_FALSE(encodeCode128(std::string(1, '\x7f')).ok);
}
