// SPDX-License-Identifier: MIT
#include "wallet/EanEncoder.h"

#include "wallet/Gs1.h"

namespace wallet {

namespace {

const char *const kLPatterns[] = {
    "0001101", "0011001", "0010011", "0111101", "0100011",
    "0110001", "0101111", "0111011", "0110111", "0001011"
};
const char *const kGPatterns[] = {
    "0100111", "0110011", "0011011", "0100001", "0011101",
    "0111001", "0000101", "0010001", "0001001", "0010111"
};
const char *const kRPatterns[] = {
    "1110010", "1100110", "1101100", "1000010", "1011100",
    "1001110", "1010000", "1000100", "1001000", "1110100"
};
const char *const kEan13Parity[] = {
    "LLLLLL", "LLGLGG", "LLGGLG", "LLGGGL", "LGLLGG",
    "LGGLLG", "LGGGLL", "LGLGLG", "LGLGGL", "LGGLGL"
};

bool hasOnlyDigits(const std::string &data)
{
    for (std::string::size_type i = 0; i < data.size(); ++i) {
        if (data[i] < '0' || data[i] > '9')
            return false;
    }
    return true;
}

EncodeResult failure(const std::string &message)
{
    EncodeResult result;
    result.error = message;
    return result;
}

void appendPattern(std::string *bits, const char *pattern)
{
    bits->append(pattern);
}

void appendDigitPattern(std::string *bits, const char *const patterns[], char digit)
{
    appendPattern(bits, patterns[digit - '0']);
}

EncodeResult makeResult(const std::string &bits, int quietZone, const std::string &humanReadable)
{
    EncodeResult result;
    result.ok = true;
    result.matrix.width = static_cast<int>(bits.size());
    result.matrix.height = 1;
    result.matrix.quietZone = quietZone;
    result.matrix.humanReadable = humanReadable;
    result.matrix.modules.reserve(bits.size());
    for (std::string::size_type i = 0; i < bits.size(); ++i)
        result.matrix.modules.push_back(bits[i] == '1');
    return result;
}

bool prepareData(const std::string &data, std::string *digits, std::string *error,
                 std::string::size_type dataLength, std::string::size_type fullLength)
{
    if (data.empty()) {
        *error = "Input must not be empty";
        return false;
    }
    if (!hasOnlyDigits(data)) {
        *error = "Input must contain only digits";
        return false;
    }
    if (data.size() == dataLength) {
        *digits = data;
        digits->push_back(static_cast<char>('0' + gs1CheckDigit(data)));
        return true;
    }
    if (data.size() == fullLength) {
        if (!gs1HasValidCheckDigit(data)) {
            *error = "Input has an invalid GS1 check digit";
            return false;
        }
        *digits = data;
        return true;
    }
    *error = "Input has an invalid number of digits";
    return false;
}

std::string encodeEan13Bits(const std::string &digits)
{
    std::string bits;
    bits.reserve(95);
    appendPattern(&bits, "101");
    const char *parity = kEan13Parity[digits[0] - '0'];
    for (int i = 0; i < 6; ++i) {
        const char *const *patterns = (parity[i] == 'L') ? kLPatterns : kGPatterns;
        appendDigitPattern(&bits, patterns, digits[i + 1]);
    }
    appendPattern(&bits, "01010");
    for (int i = 7; i < 13; ++i)
        appendDigitPattern(&bits, kRPatterns, digits[i]);
    appendPattern(&bits, "101");
    return bits;
}

} // namespace

EncodeResult encodeEan13(const std::string &data)
{
    std::string digits;
    std::string error;
    if (!prepareData(data, &digits, &error, 12, 13))
        return failure(error);
    return makeResult(encodeEan13Bits(digits), 11, digits);
}

EncodeResult encodeEan8(const std::string &data)
{
    std::string digits;
    std::string error;
    if (!prepareData(data, &digits, &error, 7, 8))
        return failure(error);

    std::string bits;
    bits.reserve(67);
    appendPattern(&bits, "101");
    for (int i = 0; i < 4; ++i)
        appendDigitPattern(&bits, kLPatterns, digits[i]);
    appendPattern(&bits, "01010");
    for (int i = 4; i < 8; ++i)
        appendDigitPattern(&bits, kRPatterns, digits[i]);
    appendPattern(&bits, "101");
    return makeResult(bits, 7, digits);
}

EncodeResult encodeUpcA(const std::string &data)
{
    std::string digits;
    std::string error;
    if (!prepareData(data, &digits, &error, 11, 12))
        return failure(error);

    std::string bits;
    bits.reserve(95);
    appendPattern(&bits, "101");
    for (int i = 0; i < 6; ++i)
        appendDigitPattern(&bits, kLPatterns, digits[i]);
    appendPattern(&bits, "01010");
    for (int i = 6; i < 12; ++i)
        appendDigitPattern(&bits, kRPatterns, digits[i]);
    appendPattern(&bits, "101");
    return makeResult(bits, 9, digits);
}

} // namespace wallet
