// SPDX-License-Identifier: MIT
#ifndef LOYALTY_BARCODEFORMAT_H
#define LOYALTY_BARCODEFORMAT_H

#include <string>

namespace loyalty {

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
    BarcodeNone    = 7   // card has no barcode, only a number shown as text
};

// Stable, lower-case identifier used in backups ("ean13", "code128", ...).
std::string barcodeFormatToString(BarcodeFormat format);

// Inverse of barcodeFormatToString. Returns BarcodeUnknown for unknown input.
BarcodeFormat barcodeFormatFromString(const std::string &name);

} // namespace loyalty

#endif // LOYALTY_BARCODEFORMAT_H
