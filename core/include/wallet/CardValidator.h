// SPDX-License-Identifier: MIT
#ifndef WALLET_CARDVALIDATOR_H
#define WALLET_CARDVALIDATOR_H

#include "wallet/Card.h"

#include <string>
#include <vector>

namespace wallet {

struct ValidationError {
    enum Field { Name, Number, Format, Website };
    Field field;
    std::string message;
};

std::vector<ValidationError> validateCard(const Card &card);
std::string normalizeCardNumber(const std::string &number, BarcodeFormat format);

// Best guess of the barcode type for a number typed by the user: a valid
// EAN-13 / EAN-8 / UPC-A number (spaces and dashes ignored) gets that format,
// other printable ASCII gets Code 128, anything else (e.g. non-ASCII text) QR.
BarcodeFormat guessBarcodeFormat(const std::string &number);

} // namespace wallet

#endif // WALLET_CARDVALIDATOR_H
