// SPDX-License-Identifier: MIT
#ifndef WALLET_GS1_H
#define WALLET_GS1_H

#include <string>

namespace wallet {

// Returns the GS1 mod-10 check digit for digit-only input, or -1 for non-digit input.
int gs1CheckDigit(const std::string &digitsWithoutCheck);

// Returns true when `digits` contains only digits and its final digit is a valid GS1 check digit.
bool gs1HasValidCheckDigit(const std::string &digits);

} // namespace wallet

#endif // WALLET_GS1_H
