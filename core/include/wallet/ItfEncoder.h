// SPDX-License-Identifier: MIT
#ifndef WALLET_ITFENCODER_H
#define WALLET_ITFENCODER_H

#include "wallet/BarcodeMatrix.h"

#include <string>

namespace wallet {

// Interleaved 2 of 5 (ITF). Digits only; an odd number of digits gets a
// leading 0. No check digit is added. Narrow:wide = 1:3.
EncodeResult encodeItf(const std::string &data);

} // namespace wallet

#endif // WALLET_ITFENCODER_H
