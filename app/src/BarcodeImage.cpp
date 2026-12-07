// SPDX-License-Identifier: MIT
#include "BarcodeImage.h"

#include "wallet/BarcodeFormat.h"
#include "wallet/BarcodeMatrix.h"
#include "wallet/Code128Encoder.h"
#include "wallet/Code39Encoder.h"
#include "wallet/CodabarEncoder.h"
#include "wallet/ItfEncoder.h"
#include "wallet/EanEncoder.h"
#include "wallet/QrEncoder.h"

#include <bb/ImageData>
#include <bb/cascades/Image>
#include <QByteArray>
#include <QVariant>

namespace {

wallet::EncodeResult encode(wallet::BarcodeFormat format, const std::string &number)
{
    switch (format) {
    case wallet::BarcodeEan13:
        return wallet::encodeEan13(number);
    case wallet::BarcodeEan8:
        return wallet::encodeEan8(number);
    case wallet::BarcodeUpcA:
        return wallet::encodeUpcA(number);
    case wallet::BarcodeUpcE:
        return wallet::encodeUpcE(number);
    case wallet::BarcodeCode128:
        return wallet::encodeCode128(number);
    case wallet::BarcodeCode39:
        return wallet::encodeCode39(number);
    case wallet::BarcodeCodabar:
        return wallet::encodeCodabar(number);
    case wallet::BarcodeItf:
        return wallet::encodeItf(number);
    case wallet::BarcodeQr:
        return wallet::encodeQr(number);
    default: {
        wallet::EncodeResult result;
        result.error = "Unsupported barcode format";
        return result;
    }
    }
}

void setBlack(unsigned char *pixels, int width, int x, int y)
{
    const int offset = (y * width + x) * 4;
    pixels[offset] = 0;
    pixels[offset + 1] = 0;
    pixels[offset + 2] = 0;
    pixels[offset + 3] = 255;
}

std::string toUtf8(const QString &text)
{
    const QByteArray utf8 = text.toUtf8();
    return std::string(utf8.constData(), static_cast<size_t>(utf8.size()));
}

} // namespace

BarcodeImage::BarcodeImage(QObject *parent) :
    QObject(parent)
{
}

QVariant BarcodeImage::image(const QString &formatName, const QString &number,
                              int maxWidth, int maxHeight)
{
    if (maxWidth <= 0 || maxHeight <= 0)
        return QVariant();

    if (maxWidth > 2048)
        maxWidth = 2048;
    if (maxHeight > 2048)
        maxHeight = 2048;

    const wallet::BarcodeFormat format =
        wallet::barcodeFormatFromString(std::string(formatName.toLatin1().constData()));
    const wallet::EncodeResult result = encode(format, toUtf8(number));
    if (!result.ok || !result.matrix.isValid())
        return QVariant();

    const wallet::BarcodeMatrix &matrix = result.matrix;
    const bool isQr = format == wallet::BarcodeQr;
    const bool isOneDimensional = matrix.height == 1;
    const bool rotateOneDimensional = isOneDimensional && maxHeight > maxWidth;

    int scale = 1;
    int imageWidth = maxWidth;
    int imageHeight = maxHeight;
    int offsetX = 0;
    int offsetY = 0;
    if (isQr) {
        const int moduleWidth = matrix.width + 2 * matrix.quietZone;
        const int moduleHeight = matrix.height + 2 * matrix.quietZone;
        const int scaleX = maxWidth / moduleWidth;
        const int scaleY = maxHeight / moduleHeight;
        scale = scaleX < scaleY ? scaleX : scaleY;
        if (scale < 1)
            return QVariant();
        offsetX = (maxWidth - moduleWidth * scale) / 2;
        offsetY = (maxHeight - moduleHeight * scale) / 2;
    } else {
        const int moduleCount = matrix.width + 2 * matrix.quietZone;
        const int available = rotateOneDimensional ? maxHeight : maxWidth;
        if (moduleCount > available)
            return QVariant();
        scale = available / moduleCount;
        if (rotateOneDimensional)
            offsetY = (maxHeight - moduleCount * scale) / 2;
        else
            offsetX = (maxWidth - moduleCount * scale) / 2;
    }

    QByteArray pixels(imageWidth * imageHeight * 4, static_cast<char>(255));
    unsigned char *data = reinterpret_cast<unsigned char *>(pixels.data());

    if (isQr) {
        for (int y = 0; y < matrix.height; ++y) {
            for (int x = 0; x < matrix.width; ++x) {
                if (!matrix.at(x, y))
                    continue;
                const int startX = offsetX + (matrix.quietZone + x) * scale;
                const int startY = offsetY + (matrix.quietZone + y) * scale;
                for (int pixelY = 0; pixelY < scale; ++pixelY) {
                    for (int pixelX = 0; pixelX < scale; ++pixelX)
                        setBlack(data, imageWidth, startX + pixelX, startY + pixelY);
                }
            }
        }
    } else {
        for (int x = 0; x < matrix.width; ++x) {
            if (!matrix.at(x, 0))
                continue;
            if (rotateOneDimensional) {
                const int startY = offsetY + (matrix.quietZone + x) * scale;
                for (int pixelY = 0; pixelY < scale; ++pixelY) {
                    for (int pixelX = 0; pixelX < imageWidth; ++pixelX)
                        setBlack(data, imageWidth, pixelX, startY + pixelY);
                }
            } else {
                const int startX = offsetX + (matrix.quietZone + x) * scale;
                for (int pixelY = 0; pixelY < imageHeight; ++pixelY) {
                    for (int pixelX = 0; pixelX < scale; ++pixelX)
                        setBlack(data, imageWidth, startX + pixelX, pixelY);
                }
            }
        }
    }

    const bb::ImageData imageData = bb::ImageData::fromPixels(
        data, bb::PixelFormat::RGBA_Premultiplied, imageWidth, imageHeight, imageWidth * 4);
    return QVariant::fromValue(bb::cascades::Image(imageData));
}
