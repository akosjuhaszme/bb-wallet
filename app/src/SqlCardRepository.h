// SPDX-License-Identifier: MIT
#ifndef WALLET_SQLCARDREPOSITORY_H
#define WALLET_SQLCARDREPOSITORY_H

#include "wallet/CardRepository.h"

#include <QtCore/QString>
#include <QtSql/QSqlDatabase>

namespace wallet {

class SqlCardRepository : public CardRepository {
public:
    explicit SqlCardRepository(QString *error = 0);
    virtual ~SqlCardRepository();

    bool isOpen() const;
    QString errorString() const;

    virtual std::vector<Card> list(CardSort sort) const;
    virtual bool get(int64_t id, Card *out) const;
    virtual int64_t add(const Card &card);
    virtual bool update(const Card &card);
    virtual bool remove(int64_t id);
    virtual int count() const;
    virtual bool addPoints(int64_t cardId, int64_t delta, const std::string &note,
                           PointsTransaction *out);
    virtual std::vector<PointsTransaction> pointsHistory(int64_t cardId) const;
    virtual bool restorePointsHistory(int64_t cardId,
                                      const std::vector<PointsTransaction> &newestFirst);

private:
    bool migrateDatabase();
    void setError(const QString &message, QString *out);

    QSqlDatabase database;
    QString connectionName;
    QString error;
    bool ready;
    bool registered;
};

} // namespace wallet

#endif // WALLET_SQLCARDREPOSITORY_H
