// SPDX-License-Identifier: MIT
#ifndef WALLET_QRENCODER_H
#define WALLET_QRENCODER_H

#include "wallet/BarcodeMatrix.h"

#include <string>

namespace wallet {

EncodeResult encodeQr(const std::string &utf8Data);

} // namespace wallet

#endif // WALLET_QRENCODER_H
