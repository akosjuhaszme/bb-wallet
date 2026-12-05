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

} // namespace wallet

#endif // WALLET_CARDVALIDATOR_H
