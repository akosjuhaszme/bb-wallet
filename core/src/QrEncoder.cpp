// SPDX-License-Identifier: MIT
#include "wallet/QrEncoder.h"

#include "qrcodegen.h"

#include <stdint.h>
#include <vector>

namespace wallet {

EncodeResult encodeQr(const std::string &utf8Data)
{
    EncodeResult result;
    const size_t byteBufferSize = qrcodegen_calcSegmentBufferSize(
        qrcodegen_Mode_BYTE, utf8Data.size());
    if (byteBufferSize == static_cast<size_t>(-1)) {
        result.error = "QR data is too long to encode";
        return result;
    }

    std::vector<uint8_t> bytes(utf8Data.size());
    bool hasNonAscii = false;
    for (std::size_t i = 0; i < utf8Data.size(); ++i) {
        const uint8_t byte = static_cast<uint8_t>(static_cast<unsigned char>(utf8Data[i]));
        bytes[i] = byte;
        if (byte > 0x7F)
            hasNonAscii = true;
    }

    std::vector<uint8_t> byteSegmentBuffer(byteBufferSize);
    uint8_t eciBuffer[3] = {0, 0, 0};
    struct qrcodegen_Segment segments[2];
    size_t segmentCount = 0;
    if (hasNonAscii)
        segments[segmentCount++] = qrcodegen_makeEci(26, eciBuffer);
    segments[segmentCount++] = qrcodegen_makeBytes(
        bytes.empty() ? 0 : &bytes[0], bytes.size(),
        byteSegmentBuffer.empty() ? 0 : &byteSegmentBuffer[0]);

    std::vector<uint8_t> tempBuffer(qrcodegen_BUFFER_LEN_MAX);
    std::vector<uint8_t> qr(qrcodegen_BUFFER_LEN_MAX);
    if (!qrcodegen_encodeSegmentsAdvanced(
            segments, segmentCount, qrcodegen_Ecc_MEDIUM, 1, 40,
            qrcodegen_Mask_AUTO, false, &tempBuffer[0], &qr[0])) {
        result.error = "QR data is too long to encode";
        return result;
    }

    const int size = qrcodegen_getSize(&qr[0]);
    result.matrix.width = size;
    result.matrix.height = size;
    result.matrix.quietZone = 4;
    result.matrix.modules.reserve(static_cast<std::size_t>(size) * size);
    for (int y = 0; y < size; ++y) {
        for (int x = 0; x < size; ++x)
            result.matrix.modules.push_back(qrcodegen_getModule(&qr[0], x, y));
    }
    result.ok = true;
    return result;
}

} // namespace wallet
