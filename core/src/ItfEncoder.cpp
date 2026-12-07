// SPDX-License-Identifier: MIT
#include "wallet/ItfEncoder.h"

#include <limits.h>

namespace wallet {

namespace {

// 5 elements per digit; bit 4 = first element, a set bit is wide.
const unsigned int kDigits[] = {
    0x06, 0x11, 0x09, 0x18, 0x05, 0x14, 0x0c, 0x03, 0x12, 0x0a
};

const int kWide = 3;

void append(std::vector<bool> &modules, bool bar, int width)
{
    for (int i = 0; i < width; ++i)
        modules.push_back(bar);
}

} // namespace

EncodeResult encodeItf(const std::string &data)
{
    EncodeResult result;
    if (data.empty()) {
        result.error = "data must not be empty";
        return result;
    }
    for (std::size_t i = 0; i < data.size(); ++i) {
        if (data[i] < '0' || data[i] > '9') {
            result.error = "ITF accepts digits only";
            return result;
        }
    }
    // Each digit pair is 2 * (2 wide + 3 narrow) = 18 modules.
    if (data.size() > static_cast<std::size_t>(INT_MAX / 10)) {
        result.error = "data is too long";
        return result;
    }

    const std::string digits = data.size() % 2 == 1 ? "0" + data : data;
    std::vector<bool> &modules = result.matrix.modules;

    // Start: narrow bar, narrow space, narrow bar, narrow space.
    append(modules, true, 1);
    append(modules, false, 1);
    append(modules, true, 1);
    append(modules, false, 1);

    for (std::size_t i = 0; i < digits.size(); i += 2) {
        const unsigned int bars = kDigits[digits[i] - '0'];
        const unsigned int spaces = kDigits[digits[i + 1] - '0'];
        for (int element = 0; element < 5; ++element) {
            const unsigned int bit = 1U << (4 - element);
            append(modules, true, (bars & bit) ? kWide : 1);
            append(modules, false, (spaces & bit) ? kWide : 1);
        }
    }

    // Stop: wide bar, narrow space, narrow bar.
    append(modules, true, kWide);
    append(modules, false, 1);
    append(modules, true, 1);

    result.matrix.width = static_cast<int>(modules.size());
    result.matrix.height = 1;
    result.matrix.quietZone = 10;
    result.matrix.humanReadable = digits;
    result.ok = true;
    return result;
}

} // namespace wallet
