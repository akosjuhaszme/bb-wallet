// SPDX-License-Identifier: MIT
#ifndef WALLET_SQLCARDREPOSITORYMAPPING_H
#define WALLET_SQLCARDREPOSITORYMAPPING_H

#include "wallet/Card.h"
#include "wallet/PointsTransaction.h"

#include <QtCore/QByteArray>
#include <QtCore/QString>
#include <QtCore/QVariant>
#include <QtSql/QSqlQuery>

namespace wallet {
namespace sqlcardrepository {

static const int SchemaVersion = 2;
static const char CreateCardsTableSql[] =
    "CREATE TABLE cards ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "kind INTEGER NOT NULL DEFAULT 1,"
    "name TEXT NOT NULL,"
    "issuer TEXT NOT NULL DEFAULT '',"
    "number TEXT NOT NULL,"
    "format INTEGER NOT NULL,"
    "color_argb INTEGER NOT NULL,"
    "points INTEGER NOT NULL DEFAULT 0,"
    "website TEXT NOT NULL DEFAULT '',"
    "notes TEXT NOT NULL DEFAULT '',"
    "logo_path TEXT,"
    "photo_front TEXT,"
    "photo_back TEXT,"
    "sort_order INTEGER NOT NULL DEFAULT 0,"
    "use_count INTEGER NOT NULL DEFAULT 0,"
    "created_at INTEGER NOT NULL,"
    "updated_at INTEGER NOT NULL"
    ")";
static const char CreatePointsTransactionsTableSql[] =
    "CREATE TABLE points_transactions ("
    "id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "card_id INTEGER NOT NULL REFERENCES cards(id) ON DELETE CASCADE,"
    "delta INTEGER NOT NULL,"
    "balance_after INTEGER NOT NULL,"
    "created_at INTEGER NOT NULL,"
    "note TEXT NOT NULL DEFAULT ''"
    ")";
static const char CreatePointsTransactionsIndexSql[] =
    "CREATE INDEX points_transactions_card_id_idx ON points_transactions(card_id)";
static const char GetCardSql[] =
    "SELECT id, kind, name, issuer, number, format, color_argb, points, "
    "website, notes, sort_order, use_count, created_at, updated_at "
    "FROM cards WHERE id = :id";
static const char ListByNameSql[] =
    "SELECT id, kind, name, issuer, number, format, color_argb, points, "
    "website, notes, sort_order, use_count, created_at, updated_at "
    "FROM cards ORDER BY name COLLATE NOCASE ASC, id ASC";
static const char ListByIssuerSql[] =
    "SELECT id, kind, name, issuer, number, format, color_argb, points, "
    "website, notes, sort_order, use_count, created_at, updated_at "
    "FROM cards ORDER BY issuer COLLATE NOCASE ASC, id ASC";
static const char ListByMostUsedSql[] =
    "SELECT id, kind, name, issuer, number, format, color_argb, points, "
    "website, notes, sort_order, use_count, created_at, updated_at "
    "FROM cards ORDER BY use_count DESC, id ASC";
static const char ListByManualSql[] =
    "SELECT id, kind, name, issuer, number, format, color_argb, points, "
    "website, notes, sort_order, use_count, created_at, updated_at "
    "FROM cards ORDER BY sort_order ASC, id ASC";
static const char InsertCardSql[] =
    "INSERT INTO cards "
    "(kind, name, issuer, number, format, color_argb, points, website, notes, "
    "sort_order, use_count, created_at, updated_at) "
    "VALUES (:kind, :name, :issuer, :number, :format, :color_argb, :points, "
    ":website, :notes, :sort_order, :use_count, :created_at, :updated_at)";
static const char UpdateCardSql[] =
    "UPDATE cards SET kind = :kind, name = :name, issuer = :issuer, "
    "number = :number, format = :format, color_argb = :color_argb, "
    "points = :points, website = :website, notes = :notes, "
    "sort_order = :sort_order, use_count = :use_count, updated_at = :updated_at "
    "WHERE id = :id";
static const char RemoveCardSql[] = "DELETE FROM cards WHERE id = :id";
static const char RemovePointsTransactionsSql[] =
    "DELETE FROM points_transactions WHERE card_id = :card_id";
static const char CountCardsSql[] = "SELECT COUNT(*) FROM cards";
static const char GetPointsBalanceSql[] = "SELECT points FROM cards WHERE id = :card_id";
static const char UpdatePointsBalanceSql[] =
    "UPDATE cards SET points = :points WHERE id = :card_id";
static const char InsertPointsTransactionSql[] =
    "INSERT INTO points_transactions (card_id, delta, balance_after, created_at, note) "
    "VALUES (:card_id, :delta, :balance_after, :created_at, :note)";
static const char ListPointsHistorySql[] =
    "SELECT id, card_id, delta, balance_after, created_at, note "
    "FROM points_transactions WHERE card_id = :card_id ORDER BY id DESC";

inline void bindCardFields(QSqlQuery *query, const Card &card)
{
    query->bindValue(":kind", card.kind);
    query->bindValue(":name", QString::fromUtf8(card.name.c_str()));
    query->bindValue(":issuer", QString::fromUtf8(card.issuer.c_str()));
    query->bindValue(":number", QString::fromUtf8(card.number.c_str()));
    query->bindValue(":format", static_cast<int>(card.format));
    query->bindValue(":color_argb", static_cast<qlonglong>(card.colorArgb));
    query->bindValue(":points", static_cast<qlonglong>(card.points));
    query->bindValue(":website", QString::fromUtf8(card.website.c_str()));
    query->bindValue(":notes", QString::fromUtf8(card.notes.c_str()));
    query->bindValue(":sort_order", card.sortOrder);
    query->bindValue(":use_count", card.useCount);
}

inline void mapUtf8Value(const QVariant &value, std::string *out)
{
    const QByteArray utf8 = value.toString().toUtf8();
    out->assign(utf8.constData(), static_cast<std::size_t>(utf8.size()));
}

inline bool mapRowToCard(const QSqlQuery &row, Card *out)
{
    if (out == 0)
        return false;

    Card card;
    card.id = row.value(0).toLongLong();
    card.kind = row.value(1).toInt();
    mapUtf8Value(row.value(2), &card.name);
    mapUtf8Value(row.value(3), &card.issuer);
    mapUtf8Value(row.value(4), &card.number);
    card.format = static_cast<BarcodeFormat>(row.value(5).toInt());
    card.colorArgb = static_cast<uint32_t>(row.value(6).toUInt());
    card.points = row.value(7).toLongLong();
    mapUtf8Value(row.value(8), &card.website);
    mapUtf8Value(row.value(9), &card.notes);
    card.sortOrder = row.value(10).toInt();
    card.useCount = row.value(11).toInt();
    card.createdAt = row.value(12).toLongLong();
    card.updatedAt = row.value(13).toLongLong();
    *out = card;
    return true;
}

inline bool mapRowToPointsTransaction(const QSqlQuery &row, PointsTransaction *out)
{
    if (out == 0)
        return false;

    PointsTransaction transaction;
    transaction.id = row.value(0).toLongLong();
    transaction.cardId = row.value(1).toLongLong();
    transaction.delta = row.value(2).toLongLong();
    transaction.balanceAfter = row.value(3).toLongLong();
    transaction.createdAt = row.value(4).toLongLong();
    mapUtf8Value(row.value(5), &transaction.note);
    *out = transaction;
    return true;
}

} // namespace sqlcardrepository
} // namespace wallet

#endif // WALLET_SQLCARDREPOSITORYMAPPING_H
