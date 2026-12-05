// SPDX-License-Identifier: MIT
#include "wallet/Code39Encoder.h"

#include <limits.h>

namespace wallet {

namespace {

struct Encoding {
    char character;
    unsigned int wideElements;
};

const Encoding kEncodings[] = {
    {'0', 0x034}, {'1', 0x121}, {'2', 0x061}, {'3', 0x160},
    {'4', 0x031}, {'5', 0x130}, {'6', 0x070}, {'7', 0x025},
    {'8', 0x124}, {'9', 0x064}, {'A', 0x109}, {'B', 0x049},
    {'C', 0x148}, {'D', 0x019}, {'E', 0x118}, {'F', 0x058},
    {'G', 0x00d}, {'H', 0x10c}, {'I', 0x04c}, {'J', 0x01c},
    {'K', 0x103}, {'L', 0x043}, {'M', 0x142}, {'N', 0x013},
    {'O', 0x112}, {'P', 0x052}, {'Q', 0x007}, {'R', 0x106},
    {'S', 0x046}, {'T', 0x016}, {'U', 0x181}, {'V', 0x0c1},
    {'W', 0x1c0}, {'X', 0x091}, {'Y', 0x190}, {'Z', 0x0d0},
    {'-', 0x085}, {'.', 0x184}, {' ', 0x0c4}, {'$', 0x0a8},
    {'/', 0x0a2}, {'+', 0x08a}, {'%', 0x02a}, {'*', 0x094}
};

const int kDataCharacterCount = 43;

const Encoding *findEncoding(char character)
{
    const int encodingCount = sizeof(kEncodings) / sizeof(kEncodings[0]);
    for (int i = 0; i < encodingCount; ++i) {
        if (kEncodings[i].character == character)
            return &kEncodings[i];
    }
    return 0;
}

int checksumIndex(char character)
{
    for (int i = 0; i < kDataCharacterCount; ++i) {
        if (kEncodings[i].character == character)
            return i;
    }
    return -1;
}

} // namespace

EncodeResult encodeCode39(const std::string &data, bool addMod43Checksum)
{
    EncodeResult result;
    if (data.empty()) {
        result.error = "data must not be empty";
        return result;
    }

    const std::size_t maxWidth = static_cast<std::size_t>(INT_MAX);
    const std::size_t maxSymbolCount = (maxWidth + 1U) / 16U;
    const std::size_t extraSymbols = addMod43Checksum ? 3U : 2U;
    if (data.size() > maxSymbolCount - extraSymbols) {
        result.error = "data is too long";
        return result;
    }

    std::string normalized;
    normalized.reserve(data.size() + (addMod43Checksum ? 1U : 0U));
    int checksum = 0;
    for (std::size_t i = 0; i < data.size(); ++i) {
        char character = data[i];
        if (character >= 'a' && character <= 'z')
            character = static_cast<char>(character - 'a' + 'A');

        const int index = checksumIndex(character);
        if (index < 0) {
            result.error = "unsupported character";
            return result;
        }
        normalized += character;
        checksum = (checksum + index) % kDataCharacterCount;
    }

    if (addMod43Checksum)
        normalized += kEncodings[checksum].character;

    std::string symbols;
    symbols.reserve(normalized.size() + 2U);
    symbols += '*';
    symbols += normalized;
    symbols += '*';

    const std::size_t width = symbols.size() * 16U - 1U;
    result.matrix.width = static_cast<int>(width);
    result.matrix.height = 1;
    result.matrix.quietZone = 10;
    result.matrix.humanReadable = normalized;
    result.matrix.modules.reserve(width);

    for (std::size_t symbol = 0; symbol < symbols.size(); ++symbol) {
        const Encoding *encoding = findEncoding(symbols[symbol]);
        for (int element = 0; element < 9; ++element) {
            const bool bar = element % 2 == 0;
            const bool wide = (encoding->wideElements & (1U << (8 - element))) != 0;
            const int elementWidth = wide ? 3 : 1;
            for (int module = 0; module < elementWidth; ++module)
                result.matrix.modules.push_back(bar);
        }
        if (symbol + 1 < symbols.size())
            result.matrix.modules.push_back(false);
    }

    result.ok = true;
    return result;
}

} // namespace wallet
