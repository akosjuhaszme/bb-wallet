// SPDX-License-Identifier: MIT
#ifndef LOYALTY_BARCODEMATRIX_H
#define LOYALTY_BARCODEMATRIX_H

#include <string>
#include <vector>

namespace loyalty {

// Output of every barcode encoder: a grid of modules (true = dark / bar).
// 1-D barcodes have height 1 and one entry per module (narrowest bar width).
// The quiet zone is NOT included in `modules`; renderers add `quietZone` light modules on each side.
struct BarcodeMatrix {
    BarcodeMatrix() : width(0), height(0), quietZone(0) {}

    int width;
    int height;
    int quietZone;               // recommended light margin in modules, per side
    std::vector<bool> modules;   // row-major, size == width * height
    std::string humanReadable;   // text to print under 1-D codes (e.g. with check digit added)

    bool isValid() const { return width > 0 && height > 0 && (int)modules.size() == width * height; }
    bool at(int x, int y) const { return modules[y * width + x]; }
};

// Result of an encoder call. On failure `ok` is false and `error` explains why (English, for logs/UI).
struct EncodeResult {
    EncodeResult() : ok(false) {}
    bool ok;
    std::string error;
    BarcodeMatrix matrix;
};

// Helper for tests and debugging: renders row `y` as a string of '1' (dark) and '0' (light).
inline std::string rowToBits(const BarcodeMatrix &m, int y = 0)
{
    std::string s;
    s.reserve(m.width);
    for (int x = 0; x < m.width; ++x)
        s += m.at(x, y) ? '1' : '0';
    return s;
}

} // namespace loyalty

#endif // LOYALTY_BARCODEMATRIX_H
