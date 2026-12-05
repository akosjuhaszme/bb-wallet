// SPDX-License-Identifier: MIT
#ifndef WALLET_BACKUP_H
#define WALLET_BACKUP_H

#include "wallet/Card.h"

#include <stdint.h>
#include <string>
#include <vector>

namespace wallet {

struct BackupReadResult {
    BackupReadResult() : ok(false), version(0) {}

    bool ok;
    std::string error;
    int version;
    std::vector<Card> cards;
    std::vector<std::string> warnings;
};

std::string writeBackup(const std::vector<Card> &cards, int64_t exportedAt);
BackupReadResult readBackup(const std::string &json);

class BackupWriter {
public:
    static std::string write(const std::vector<Card> &cards, int64_t exportedAt)
    {
        return writeBackup(cards, exportedAt);
    }
};

class BackupReader {
public:
    static BackupReadResult read(const std::string &json)
    {
        return readBackup(json);
    }
};

} // namespace wallet

#endif // WALLET_BACKUP_H
