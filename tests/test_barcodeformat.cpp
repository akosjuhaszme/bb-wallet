#include "doctest.h"
#include "loyalty/BarcodeFormat.h"

using namespace loyalty;

TEST_CASE("barcode format names round-trip")
{
    const BarcodeFormat all[] = { BarcodeEan13, BarcodeEan8, BarcodeUpcA, BarcodeCode128,
                                  BarcodeCode39, BarcodeQr, BarcodeNone };
    for (unsigned i = 0; i < sizeof(all) / sizeof(all[0]); ++i)
        CHECK(barcodeFormatFromString(barcodeFormatToString(all[i])) == all[i]);
}

TEST_CASE("unknown barcode format names")
{
    CHECK(barcodeFormatFromString("") == BarcodeUnknown);
    CHECK(barcodeFormatFromString("EAN13") == BarcodeUnknown); // names are case-sensitive
    CHECK(barcodeFormatToString(BarcodeUnknown) == "unknown");
}
