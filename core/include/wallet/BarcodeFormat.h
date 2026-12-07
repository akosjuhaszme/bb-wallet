// SPDX-License-Identifier: MIT
#ifndef WALLET_BARCODEFORMAT_H
#define WALLET_BARCODEFORMAT_H

#include <string>

namespace wallet {

// Barcode symbologies a loyalty card can be stored and displayed as.
// Keep the numeric values stable: they are persisted in the database and in backups.
enum BarcodeFormat {
    BarcodeUnknown = 0,
    BarcodeEan13   = 1,
    BarcodeEan8    = 2,
    BarcodeUpcA    = 3,
    BarcodeCode128 = 4,
    BarcodeCode39  = 5,
    BarcodeQr      = 6,
    BarcodeNone    = 7,  // card has no barcode, only a number shown as text
    BarcodeUpcE    = 8,
    BarcodeCodabar = 9,
    BarcodeItf     = 10  // Interleaved 2 of 5
};

// Stable, lower-case identifier used in backups ("ean13", "code128", ...).
std::string barcodeFormatToString(BarcodeFormat format);

// Inverse of barcodeFormatToString. Returns BarcodeUnknown for unknown input.
BarcodeFormat barcodeFormatFromString(const std::string &name);

} // namespace wallet

#endif // WALLET_BARCODEFORMAT_H
