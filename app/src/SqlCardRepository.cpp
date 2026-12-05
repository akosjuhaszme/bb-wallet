#include "SqlCardRepository.h"

#include "SqlCardRepositoryMapping.h"

#include <QtCore/QDateTime>
#include <QtCore/QDir>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>

namespace wallet {
namespace {

QString nextConnectionName()
{
    static unsigned int sequence = 0;
    ++sequence;
    return QString::fromLatin1("wallet10_cards_%1").arg(sequence);
}

} // namespace

SqlCardRepository::SqlCardRepository(QString *error)
    : connectionName(nextConnectionName()), ready(false), registered(false)
{
    if (error != 0)
        error->clear();

    QDir home(QDir::homePath());
    if (!home.mkpath("data")) {
        setError(QString::fromLatin1("Could not create the data directory"), error);
        return;
    }

    database = QSqlDatabase::addDatabase("QSQLITE", connectionName);
    registered = true;
    database.setDatabaseName(home.filePath("data/wallet10.db"));
    if (!database.open()) {
        setError(database.lastError().text(), error);
        return;
    }

    if (!migrateDatabase()) {
        database.close();
        if (error != 0)
            *error = this->error;
        return;
    }
    ready = true;
}

SqlCardRepository::~SqlCardRepository()
{
    database.close();
    database = QSqlDatabase();
    if (registered)
        QSqlDatabase::removeDatabase(connectionName);
}

bool SqlCardRepository::isOpen() const
{
    return ready && database.isOpen();
}

QString SqlCardRepository::errorString() const
{
    return error;
}

std::vector<Card> SqlCardRepository::list(CardSort sort) const
{
    std::vector<Card> cards;
    if (!isOpen())
        return cards;

    const char *sql = sqlcardrepository::ListByManualSql;
    if (sort == SortByName)
        sql = sqlcardrepository::ListByNameSql;
    else if (sort == SortByIssuer)
        sql = sqlcardrepository::ListByIssuerSql;
    else if (sort == SortByMostUsed)
        sql = sqlcardrepository::ListByMostUsedSql;

    QSqlQuery query(database);
    if (!query.exec(QLatin1String(sql)))
        return cards;

    while (query.next()) {
        Card card;
        if (sqlcardrepository::mapRowToCard(query, &card))
            cards.push_back(card);
    }
    return cards;
}

bool SqlCardRepository::get(int64_t id, Card *out) const
{
    if (!isOpen() || out == 0)
        return false;

    QSqlQuery query(database);
    if (!query.prepare(QLatin1String(sqlcardrepository::GetCardSql)))
        return false;
    query.bindValue(":id", static_cast<qlonglong>(id));
    if (!query.exec() || !query.next())
        return false;
    return sqlcardrepository::mapRowToCard(query, out);
}

int64_t SqlCardRepository::add(const Card &card)
{
    if (!isOpen())
        return 0;

    const qlonglong now = static_cast<qlonglong>(QDateTime::currentDateTime().toTime_t());
    QSqlQuery query(database);
    if (!query.prepare(QLatin1String(sqlcardrepository::InsertCardSql)))
        return 0;
    sqlcardrepository::bindCardFields(&query, card);
    query.bindValue(":created_at", now);
    query.bindValue(":updated_at", now);
    if (!query.exec())
        return 0;
    return query.lastInsertId().toLongLong();
}

bool SqlCardRepository::update(const Card &card)
{
    if (!isOpen() || card.id <= 0)
        return false;

    Card existing;
    if (!get(card.id, &existing))
        return false;

    QSqlQuery query(database);
    if (!query.prepare(QLatin1String(sqlcardrepository::UpdateCardSql)))
        return false;
    sqlcardrepository::bindCardFields(&query, card);
    query.bindValue(":updated_at",
                    static_cast<qlonglong>(QDateTime::currentDateTime().toTime_t()));
    query.bindValue(":id", static_cast<qlonglong>(card.id));
    return query.exec() && query.numRowsAffected() > 0;
}

bool SqlCardRepository::remove(int64_t id)
{
    if (!isOpen())
        return false;

    QSqlQuery query(database);
    if (!query.prepare(QLatin1String(sqlcardrepository::RemoveCardSql)))
        return false;
    query.bindValue(":id", static_cast<qlonglong>(id));
    return query.exec() && query.numRowsAffected() > 0;
}

int SqlCardRepository::count() const
{
    if (!isOpen())
        return 0;

    QSqlQuery query(database);
    if (!query.exec(QLatin1String(sqlcardrepository::CountCardsSql)) || !query.next())
        return 0;
    return query.value(0).toInt();
}

bool SqlCardRepository::migrateDatabase()
{
    QSqlQuery query(database);
    if (!query.exec(QLatin1String("PRAGMA user_version")) || !query.next()) {
        setError(query.lastError().text(), 0);
        return false;
    }

    int version = query.value(0).toInt();
    query.finish();
    if (version > sqlcardrepository::SchemaVersion) {
        setError(QString::fromLatin1("Database schema is newer than this app supports"), 0);
        return false;
    }

    while (version < sqlcardrepository::SchemaVersion) {
        if (version != 0) {
            setError(QString::fromLatin1("No migration is available for this schema version"), 0);
            return false;
        }
        if (!database.transaction()) {
            setError(database.lastError().text(), 0);
            return false;
        }
        QSqlQuery createTable(database);
        if (!createTable.exec(QLatin1String(sqlcardrepository::CreateCardsTableSql))) {
            setError(createTable.lastError().text(), 0);
            database.rollback();
            return false;
        }
        QSqlQuery setVersion(database);
        const QString pragma = QString::fromLatin1("PRAGMA user_version = %1")
                                   .arg(sqlcardrepository::SchemaVersion);
        if (!setVersion.exec(pragma)) {
            setError(setVersion.lastError().text(), 0);
            database.rollback();
            return false;
        }
        if (!database.commit()) {
            setError(database.lastError().text(), 0);
            database.rollback();
            return false;
        }
        ++version;
    }
    return true;
}

void SqlCardRepository::setError(const QString &message, QString *out)
{
    error = message;
    if (out != 0)
        *out = error;
}

} // namespace wallet
