#include "doctest.h"
#include "wallet/BarcodeFormat.h"

using namespace wallet;

TEST_CASE("barcode format names round-trip")
{
    const BarcodeFormat all[] = { BarcodeEan13, BarcodeEan8, BarcodeUpcA, BarcodeCode128,
                                  BarcodeCode39, BarcodeQr, BarcodeNone, BarcodeUpcE };
    for (unsigned i = 0; i < sizeof(all) / sizeof(all[0]); ++i)
        CHECK(barcodeFormatFromString(barcodeFormatToString(all[i])) == all[i]);
    CHECK(BarcodeNone == 7);
    CHECK(BarcodeUpcE == 8);
    CHECK(barcodeFormatToString(BarcodeUpcE) == "upce");
}

TEST_CASE("unknown barcode format names")
{
    CHECK(barcodeFormatFromString("") == BarcodeUnknown);
    CHECK(barcodeFormatFromString("EAN13") == BarcodeUnknown); // names are case-sensitive
    CHECK(barcodeFormatToString(BarcodeUnknown) == "unknown");
}
