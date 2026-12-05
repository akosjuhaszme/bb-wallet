// SPDX-License-Identifier: MIT
#ifndef WALLET_CARD_H
#define WALLET_CARD_H

#include "wallet/BarcodeFormat.h"

#include <stdint.h>
#include <string>

namespace wallet {

// A single loyalty card. Plain value type; persistence lives behind CardRepository.
// Strings are UTF-8.
struct Card {
    Card() : id(0), kind(1), format(BarcodeUnknown), colorArgb(0xFF1E88E5u), points(0),
             sortOrder(0), useCount(0), createdAt(0), updatedAt(0) {}

    int64_t     id;          // 0 = not yet stored
    int         kind;        // 1 = loyalty card
    std::string name;        // program name shown in the list, e.g. "Coffee Club"
    std::string issuer;      // company / shop, optional
    std::string number;      // the value encoded in the barcode
    BarcodeFormat format;
    uint32_t    colorArgb;   // card colour, 0xAARRGGBB
    int64_t     points;      // current points balance
    int         sortOrder;
    int         useCount;
    std::string website;     // optional
    std::string notes;       // optional, free text
    int64_t     createdAt;   // unix seconds
    int64_t     updatedAt;   // unix seconds
};

} // namespace wallet

#endif // WALLET_CARD_H
