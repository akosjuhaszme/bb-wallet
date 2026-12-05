// SPDX-License-Identifier: MIT
#include "wallet/QrEncoder.h"

#include "QrCode.hpp"

#include <exception>
#include <stdint.h>
#include <vector>

namespace wallet {

EncodeResult encodeQr(const std::string &utf8Data)
{
    EncodeResult result;
    try {
        std::vector<uint8_t> bytes;
        bytes.reserve(utf8Data.size());
        bool hasNonAscii = false;
        for (std::string::const_iterator it = utf8Data.begin(); it != utf8Data.end(); ++it) {
            const uint8_t byte = static_cast<uint8_t>(static_cast<unsigned char>(*it));
            bytes.push_back(byte);
            if (byte > 0x7F)
                hasNonAscii = true;
        }

        std::vector<qrcodegen::QrSegment> segments;
        if (hasNonAscii)
            segments.push_back(qrcodegen::QrSegment::makeEci(26));
        segments.push_back(qrcodegen::QrSegment::makeBytes(bytes));
        const qrcodegen::QrCode qr = qrcodegen::QrCode::encodeSegments(
            segments, qrcodegen::QrCode::Ecc::MEDIUM, 1, 40, -1, false);

        const int size = qr.getSize();
        result.matrix.width = size;
        result.matrix.height = size;
        result.matrix.quietZone = 4;
        result.matrix.modules.reserve(static_cast<std::size_t>(size) * size);
        for (int y = 0; y < size; ++y) {
            for (int x = 0; x < size; ++x)
                result.matrix.modules.push_back(qr.getModule(x, y));
        }
        result.ok = true;
    } catch (const std::exception &error) {
        result.error = error.what();
    } catch (...) {
        result.error = "QR encoding failed";
    }
    return result;
}

} // namespace wallet
