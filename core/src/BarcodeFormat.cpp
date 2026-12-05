// SPDX-License-Identifier: MIT
#include "loyalty/BarcodeFormat.h"

namespace loyalty {

namespace {
struct FormatName { BarcodeFormat format; const char *name; };
const FormatName kNames[] = {
    { BarcodeEan13,   "ean13" },
    { BarcodeEan8,    "ean8" },
    { BarcodeUpcA,    "upca" },
    { BarcodeCode128, "code128" },
    { BarcodeCode39,  "code39" },
    { BarcodeQr,      "qr" },
    { BarcodeNone,    "none" }
};
const int kNameCount = sizeof(kNames) / sizeof(kNames[0]);
} // namespace

std::string barcodeFormatToString(BarcodeFormat format)
{
    for (int i = 0; i < kNameCount; ++i) {
        if (kNames[i].format == format)
            return kNames[i].name;
    }
    return "unknown";
}

BarcodeFormat barcodeFormatFromString(const std::string &name)
{
    for (int i = 0; i < kNameCount; ++i) {
        if (name == kNames[i].name)
            return kNames[i].format;
    }
    return BarcodeUnknown;
}

} // namespace loyalty
