// SPDX-License-Identifier: MIT
#ifndef WALLET_CATIMAIMPORTER_H
#define WALLET_CATIMAIMPORTER_H

#include "wallet/Card.h"

#include <string>
#include <vector>

namespace wallet {

struct CatimaImportResult {
    CatimaImportResult() : cards(), warnings() {}

    std::vector<Card> cards;
    std::vector<std::string> warnings;
};

class CatimaImporter {
public:
    static CatimaImportResult parse(const std::string &csvContent);
};

CatimaImportResult importCatimaCsv(const std::string &csvContent);

} // namespace wallet

#endif // WALLET_CATIMAIMPORTER_H
