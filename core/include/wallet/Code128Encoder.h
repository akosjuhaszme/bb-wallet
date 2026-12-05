// SPDX-License-Identifier: MIT
#ifndef WALLET_CODE128ENCODER_H
#define WALLET_CODE128ENCODER_H

#include "wallet/BarcodeMatrix.h"

#include <string>

namespace wallet {

EncodeResult encodeCode128(const std::string &data);

} // namespace wallet

#endif // WALLET_CODE128ENCODER_H
