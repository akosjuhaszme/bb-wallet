#include "wallet/Code128Encoder.h"

#include <vector>

namespace wallet {
namespace {

const char *const kPatterns[] = {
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

bool isDigit(char character)
{
    return character >= '0' && character <= '9';
}

std::size_t digitRunLength(const std::string &data, std::size_t start)
{
    std::size_t end = start;
    while (end < data.size() && isDigit(data[end]))
        ++end;
    return end - start;
}

int patternWidth(int codeword)
{
    int width = 0;
    const char *pattern = kPatterns[codeword];
    for (const char *run = pattern; *run != '\0'; ++run)
        width += *run - '0';
    return width;
}

void appendPattern(BarcodeMatrix &matrix, int codeword)
{
    const char *pattern = kPatterns[codeword];
    bool bar = true;
    for (const char *run = pattern; *run != '\0'; ++run) {
        const int count = *run - '0';
        for (int i = 0; i < count; ++i)
            matrix.modules.push_back(bar);
        bar = !bar;
    }
}

} // namespace

EncodeResult encodeCode128(const std::string &data)
{
    EncodeResult result;
    if (data.empty()) {
        result.error = "Code 128 data must not be empty";
        return result;
    }
    if (data.size() > 80) {
        result.error = "Code 128 data must not exceed 80 characters";
        return result;
    }
    for (std::size_t i = 0; i < data.size(); ++i) {
        const unsigned char character = static_cast<unsigned char>(data[i]);
        if (character < 32 || character > 126) {
            result.error = "Code 128 supports printable ASCII only";
            return result;
        }
    }

    const std::size_t leadingDigits = digitRunLength(data, 0);
    const bool allDigits = leadingDigits == data.size();
    const bool startInCodeC = leadingDigits >= 4 ||
        (allDigits && data.size() >= 2 && data.size() % 2 == 0);
    int codeSet = startInCodeC ? 1 : 0;
    std::vector<int> codewords;
    codewords.push_back(startInCodeC ? 105 : 104);

    std::size_t position = 0;
    while (position < data.size()) {
        if (codeSet == 0) {
            if (isDigit(data[position])) {
                const std::size_t runLength = digitRunLength(data, position);
                const std::size_t threshold =
                    position + runLength == data.size() ? 4 : 6;
                if (runLength >= threshold) {
                    if (runLength % 2 != 0) {
                        codewords.push_back(static_cast<unsigned char>(data[position]) - 32);
                        ++position;
                    }
                    codewords.push_back(99);
                    codeSet = 1;
                    continue;
                }
            }
            codewords.push_back(static_cast<unsigned char>(data[position]) - 32);
            ++position;
        } else if (isDigit(data[position])) {
            const std::size_t runLength = digitRunLength(data, position);
            const std::size_t pairedLength = runLength - runLength % 2;
            for (std::size_t i = 0; i < pairedLength; i += 2) {
                const int value = (data[position + i] - '0') * 10 +
                    (data[position + i + 1] - '0');
                codewords.push_back(value);
            }
            position += pairedLength;
            if (runLength % 2 != 0) {
                codewords.push_back(100);
                codeSet = 0;
            }
        } else {
            codewords.push_back(100);
            codeSet = 0;
        }
    }

    int checksum = codewords[0];
    for (std::size_t i = 1; i < codewords.size(); ++i)
        checksum += codewords[i] * static_cast<int>(i);
    codewords.push_back(checksum % 103);
    codewords.push_back(106);

    int width = 0;
    for (std::size_t i = 0; i < codewords.size(); ++i)
        width += patternWidth(codewords[i]);
    result.matrix.width = width;
    result.matrix.height = 1;
    result.matrix.quietZone = 10;
    result.matrix.humanReadable = data;
    result.matrix.modules.reserve(static_cast<std::size_t>(width));
    for (std::size_t i = 0; i < codewords.size(); ++i)
        appendPattern(result.matrix, codewords[i]);

    result.ok = true;
    return result;
}

} // namespace wallet
