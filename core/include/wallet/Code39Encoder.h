// SPDX-License-Identifier: MIT
#ifndef WALLET_CODE39ENCODER_H
#define WALLET_CODE39ENCODER_H

#include "wallet/BarcodeMatrix.h"

#include <string>

namespace wallet {

EncodeResult encodeCode39(const std::string &data, bool addMod43Checksum = false);

} // namespace wallet

#endif // WALLET_CODE39ENCODER_H
