// SPDX-License-Identifier: MIT
#ifndef WALLET_EANENCODER_H
#define WALLET_EANENCODER_H

#include "wallet/BarcodeMatrix.h"

#include <string>

namespace wallet {

// Encodes 12 data digits or a 13-digit EAN-13 value with a valid check digit.
EncodeResult encodeEan13(const std::string &data);

// Encodes 7 data digits or an 8-digit EAN-8 value with a valid check digit.
EncodeResult encodeEan8(const std::string &data);

// Encodes 11 data digits or a 12-digit UPC-A value with a valid check digit.
EncodeResult encodeUpcA(const std::string &data);

// Encodes 6 data digits (number system 0), 7 digits (number system + data),
// or an 8-digit UPC-E value with a valid check digit.
EncodeResult encodeUpcE(const std::string &data);

// Expands a valid 8-digit UPC-E value to its 12-digit UPC-A equivalent.
bool upcEToUpcA(const std::string &upcE, std::string *upcA);

} // namespace wallet

#endif // WALLET_EANENCODER_H
