// SPDX-License-Identifier: MIT
#include "wallet/CodabarEncoder.h"

#include <limits.h>

namespace wallet {

namespace {

const char kAlphabet[] = "0123456789-$:/.+ABCD";

// 7 elements (bar, space, bar, space, bar, space, bar); bit 6 = first element,
// a set bit is a wide element.
const unsigned int kEncodings[] = {
    0x003, 0x006, 0x009, 0x060, 0x012, 0x042, 0x021, 0x024, 0x030, 0x048, // 0-9
    0x00c, 0x018, 0x045, 0x051, 0x054, 0x015,                             // - $ : / . +
    0x01a, 0x029, 0x00b, 0x00e                                            // A B C D
};

const int kWide = 3;

int indexOf(char character)
{
    for (int i = 0; kAlphabet[i] != '\0'; ++i) {
        if (kAlphabet[i] == character)
            return i;
    }
    return -1;
}

char upper(char character)
{
    if (character >= 'a' && character <= 'z')
        return static_cast<char>(character - 'a' + 'A');
    return character;
}

bool isStartStop(char character)
{
    const char c = upper(character);
    return c >= 'A' && c <= 'D';
}

bool isDataCharacter(char character)
{
    const int index = indexOf(character);
    return index >= 0 && index < 16;
}

// Builds the full symbol string (with start/stop) or returns false.
bool normalize(const std::string &data, std::string *symbols, std::string *error)
{
    if (data.empty()) {
        *error = "data must not be empty";
        return false;
    }
    const bool startGiven = isStartStop(data[0]);
    const bool stopGiven = data.size() > 1 && isStartStop(data[data.size() - 1]);
    if (startGiven != stopGiven) {
        *error = "start and stop characters must both be given or both be omitted";
        return false;
    }

    const std::size_t begin = startGiven ? 1U : 0U;
    const std::size_t end = startGiven ? data.size() - 1U : data.size();
    if (begin >= end) {
        *error = "data must not be empty";
        return false;
    }

    symbols->clear();
    symbols->reserve(end - begin + 2U);
    *symbols += startGiven ? upper(data[0]) : 'A';
    for (std::size_t i = begin; i < end; ++i) {
        if (!isDataCharacter(data[i])) {
            *error = "unsupported character";
            return false;
        }
        *symbols += data[i];
    }
    *symbols += stopGiven ? upper(data[data.size() - 1]) : 'A';
    return true;
}

} // namespace

bool isValidCodabar(const std::string &data)
{
    std::string symbols;
    std::string error;
    return normalize(data, &symbols, &error);
}

EncodeResult encodeCodabar(const std::string &data)
{
    EncodeResult result;
    std::string symbols;
    if (!normalize(data, &symbols, &result.error))
        return result;

    // Each character is at most 3 wide + 4 narrow elements = 13 modules, plus a gap.
    if (symbols.size() > static_cast<std::size_t>(INT_MAX / 14)) {
        result.error = "data is too long";
        return result;
    }

    std::vector<bool> &modules = result.matrix.modules;
    for (std::size_t s = 0; s < symbols.size(); ++s) {
        const unsigned int encoding = kEncodings[indexOf(symbols[s])];
        for (int element = 0; element < 7; ++element) {
            const bool bar = element % 2 == 0;
            const bool wide = (encoding & (1U << (6 - element))) != 0;
            const int width = wide ? kWide : 1;
            for (int m = 0; m < width; ++m)
                modules.push_back(bar);
        }
        if (s + 1 < symbols.size())
            modules.push_back(false);
    }

    result.matrix.width = static_cast<int>(modules.size());
    result.matrix.height = 1;
    result.matrix.quietZone = 10;
    result.matrix.humanReadable = symbols.substr(1, symbols.size() - 2);
    result.ok = true;
    return result;
}

} // namespace wallet
