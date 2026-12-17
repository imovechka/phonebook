#include "DbStorage.h"
#include <QDate>
#include <QSqlError>
#include <QSqlQuery>
#include <QVariant>

static QString qs(const std::string& s) { return QString::fromStdString(s); }

bool DbStorage::open(const QString& host, int port, const QString& name,
                     const QString& user, const QString& password) {
    db_ = QSqlDatabase::addDatabase("QPSQL");
    db_.setHostName(host);
    db_.setPort(port);
    db_.setDatabaseName(name);
    db_.setUserName(user);
    db_.setPassword(password);
    if (!db_.open()) {
        error_ = db_.lastError().text();
        return false;
    }

    QSqlQuery q(db_);
    bool ok = q.exec("CREATE TABLE IF NOT EXISTS contacts ("
                     "id SERIAL PRIMARY KEY, last_name TEXT NOT NULL, "
                     "first_name TEXT NOT NULL, middle_name TEXT, address TEXT, "
                     "birth_date DATE, email TEXT NOT NULL)")
           && q.exec("CREATE TABLE IF NOT EXISTS phones ("
                     "id SERIAL PRIMARY KEY, "
                     "contact_id INTEGER NOT NULL REFERENCES contacts(id) ON DELETE CASCADE, "
                     "type TEXT NOT NULL, number TEXT NOT NULL)");
    if (!ok) error_ = q.lastError().text();
    return ok;
}

std::vector<Contact> DbStorage::load() {
    std::vector<Contact> contacts;
    QSqlQuery q(db_);
    if (!q.exec("SELECT id, last_name, first_name, middle_name, address, "
                "birth_date, email FROM contacts ORDER BY id")) {
        loadFailed_ = true;
        error_ = q.lastError().text();
        return contacts;
    }
    while (q.next()) {
        Contact c;
        c.lastName = q.value(1).toString().toStdString();
        c.firstName = q.value(2).toString().toStdString();
        c.middleName = q.value(3).toString().toStdString();
        c.address = q.value(4).toString().toStdString();
        c.birthDate = q.value(5).toDate().toString("dd.MM.yyyy").toStdString();
        c.email = q.value(6).toString().toStdString();

        QSqlQuery p(db_);
        p.prepare("SELECT type, number FROM phones WHERE contact_id = ? ORDER BY id");
        p.addBindValue(q.value(0));
        if (!p.exec()) {
            loadFailed_ = true;
            error_ = p.lastError().text();
        }
        while (p.next()) {
            c.phones.push_back({p.value(0).toString().toStdString(),
                                p.value(1).toString().toStdString()});
        }
        contacts.push_back(c);
    }
    return contacts;
}

// Переписываем таблицы целиком внутри транзакции:
// при любой ошибке в базе остаются старые данные
bool DbStorage::save(const std::vector<Contact>& contacts) {
    if (loadFailed_ || !db_.transaction()) return false;

    QSqlQuery q(db_);
    bool ok = q.exec("DELETE FROM contacts");

    for (size_t i = 0; ok && i < contacts.size(); i++) {
        const Contact& c = contacts[i];
        q.prepare("INSERT INTO contacts (last_name, first_name, middle_name, address, "
                  "birth_date, email) VALUES (?, ?, ?, ?, ?, ?) RETURNING id");
        q.addBindValue(qs(c.lastName));
        q.addBindValue(qs(c.firstName));
        q.addBindValue(qs(c.middleName));
        q.addBindValue(qs(c.address));
        QDate date = QDate::fromString(qs(c.birthDate), "dd.MM.yyyy");
        q.addBindValue(date.isValid() ? QVariant(date) : QVariant(QVariant::Date));
        q.addBindValue(qs(c.email));
        ok = q.exec() && q.next();
        if (!ok) break;

        QVariant id = q.value(0);
        for (const PhoneNumber& p : c.phones) {
            q.prepare("INSERT INTO phones (contact_id, type, number) VALUES (?, ?, ?)");
            q.addBindValue(id);
            q.addBindValue(qs(p.type));
            q.addBindValue(qs(p.number));
            ok = ok && q.exec();
        }
    }

    if (ok && db_.commit()) return true;
    error_ = q.lastError().text();
    db_.rollback();
    return false;
}
