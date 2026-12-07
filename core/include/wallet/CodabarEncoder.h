// SPDX-License-Identifier: MIT
#ifndef WALLET_CODABARENCODER_H
#define WALLET_CODABARENCODER_H

#include "wallet/BarcodeMatrix.h"

#include <string>

namespace wallet {

// Codabar (NW-7). Data characters: 0-9 - $ : / . +
// Start/stop characters A-D (case-insensitive) may be given at both ends;
// without them the data is wrapped in A...A. Narrow:wide = 1:3.
EncodeResult encodeCodabar(const std::string &data);

// True if encodeCodabar would accept the value.
bool isValidCodabar(const std::string &data);

} // namespace wallet

#endif // WALLET_CODABARENCODER_H
