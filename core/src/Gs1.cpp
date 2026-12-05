// SPDX-License-Identifier: MIT
#include "wallet/Gs1.h"

namespace wallet {

int gs1CheckDigit(const std::string &digitsWithoutCheck)
{
    int sum = 0;
    int weight = 3;
    for (std::string::size_type i = digitsWithoutCheck.size(); i > 0; --i) {
        const char digit = digitsWithoutCheck[i - 1];
        if (digit < '0' || digit > '9')
            return -1;
        sum += (digit - '0') * weight;
        weight = (weight == 3) ? 1 : 3;
    }
    return (10 - sum % 10) % 10;
}

bool gs1HasValidCheckDigit(const std::string &digits)
{
    if (digits.size() < 2)
        return false;
    const char checkDigit = digits[digits.size() - 1];
    if (checkDigit < '0' || checkDigit > '9')
        return false;
    const int expected = gs1CheckDigit(digits.substr(0, digits.size() - 1));
    return expected >= 0 && expected == checkDigit - '0';
}

} // namespace wallet
