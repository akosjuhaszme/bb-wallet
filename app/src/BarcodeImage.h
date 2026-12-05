// SPDX-License-Identifier: MIT
#ifndef WALLET_BARCODEIMAGE_H
#define WALLET_BARCODEIMAGE_H

#include <QObject>
#include <QString>
#include <QVariant>

class BarcodeImage : public QObject
{
    Q_OBJECT

public:
    explicit BarcodeImage(QObject *parent = 0);

    Q_INVOKABLE QVariant image(const QString &format, const QString &number,
                               int maxWidth, int maxHeight);
};

#endif
