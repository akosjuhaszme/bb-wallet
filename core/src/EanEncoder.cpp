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
const char *const kUpcEParity[] = {
    "GGGLLL", "GGLGLL", "GGLLGL", "GGLLLG", "GLGGLL",
    "GLLGGL", "GLLLGG", "GLGLGL", "GLGLLG", "GLLGLG"
};
const char *const kUpcEParityNumberSystem1[] = {
    "LLLGGG", "LLGLGG", "LLGGLG", "LLGGGL", "LGLLGG",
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

bool expandUpcEData(const std::string &digits, std::string *upcAData)
{
    if (digits.size() != 7 || (digits[0] != '0' && digits[0] != '1'))
        return false;

    const char last = digits[6];
    upcAData->clear();
    upcAData->push_back(digits[0]);
    if (last >= '0' && last <= '2') {
        upcAData->append(digits, 1, 2);
        upcAData->push_back(last);
        upcAData->append("0000");
        upcAData->append(digits, 3, 3);
    } else if (last == '3') {
        upcAData->append(digits, 1, 3);
        upcAData->append("00000");
        upcAData->append(digits, 4, 2);
    } else if (last == '4') {
        upcAData->append(digits, 1, 4);
        upcAData->append("00000");
        upcAData->push_back(digits[5]);
    } else {
        upcAData->append(digits, 1, 5);
        upcAData->append("0000");
        upcAData->push_back(last);
    }
    return true;
}

bool prepareUpcE(const std::string &data, std::string *digits, std::string *error)
{
    if (data.empty()) {
        *error = "Input must not be empty";
        return false;
    }
    if (!hasOnlyDigits(data)) {
        *error = "Input must contain only digits";
        return false;
    }
    if (data.size() == 6) {
        *digits = "0" + data;
    } else if (data.size() == 7) {
        *digits = data;
    } else if (data.size() == 8) {
        *digits = data.substr(0, 7);
        if (data[0] != '0' && data[0] != '1') {
            *error = "UPC-E number system must be 0 or 1";
            return false;
        }
        std::string upcAData;
        expandUpcEData(*digits, &upcAData);
        if (gs1CheckDigit(upcAData) != data[7] - '0') {
            *error = "Input has an invalid GS1 check digit";
            return false;
        }
        *digits = data;
        return true;
    } else {
        *error = "Input has an invalid number of digits";
        return false;
    }

    if ((*digits)[0] != '0' && (*digits)[0] != '1') {
        *error = "UPC-E number system must be 0 or 1";
        return false;
    }
    std::string upcAData;
    expandUpcEData(*digits, &upcAData);
    digits->push_back(static_cast<char>('0' + gs1CheckDigit(upcAData)));
    return true;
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

EncodeResult encodeUpcE(const std::string &data)
{
    std::string digits;
    std::string error;
    if (!prepareUpcE(data, &digits, &error))
        return failure(error);

    const char *parity = digits[0] == '0'
        ? kUpcEParity[digits[7] - '0']
        : kUpcEParityNumberSystem1[digits[7] - '0'];
    std::string bits;
    bits.reserve(51);
    appendPattern(&bits, "101");
    for (int i = 0; i < 6; ++i) {
        const char *const *patterns = parity[i] == 'L' ? kLPatterns : kGPatterns;
        appendDigitPattern(&bits, patterns, digits[i + 1]);
    }
    appendPattern(&bits, "010101");
    return makeResult(bits, 9, digits);
}

bool upcEToUpcA(const std::string &upcE, std::string *upcA)
{
    if (upcA == 0 || upcE.size() != 8 || !hasOnlyDigits(upcE) ||
        (upcE[0] != '0' && upcE[0] != '1'))
        return false;

    std::string expanded;
    if (!expandUpcEData(upcE.substr(0, 7), &expanded) ||
        gs1CheckDigit(expanded) != upcE[7] - '0')
        return false;
    expanded.push_back(upcE[7]);
    *upcA = expanded;
    return true;
}

} // namespace wallet
