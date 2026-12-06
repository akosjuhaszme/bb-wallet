// SPDX-License-Identifier: MIT
#ifndef WALLET_BACKUP_H
#define WALLET_BACKUP_H

#include "wallet/Card.h"
#include "wallet/PointsTransaction.h"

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
    // Parallel to cards: pointsHistories[i] is the points history of cards[i],
    // newest first (same order as CardRepository::pointsHistory). Entries have
    // id and cardId set to 0. Empty when the backup has no history for a card.
    std::vector<std::vector<PointsTransaction> > pointsHistories;
    std::vector<std::string> warnings;
};

std::string writeBackup(const std::vector<Card> &cards, int64_t exportedAt);
// histories is parallel to cards (newest first per card); missing or empty
// entries write no "pointsHistory" key for that card.
std::string writeBackup(const std::vector<Card> &cards,
                        const std::vector<std::vector<PointsTransaction> > &histories,
                        int64_t exportedAt);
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
