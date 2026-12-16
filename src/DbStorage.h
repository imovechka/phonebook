#pragma once
#include "ContactStorage.h"
#include <QSqlDatabase>
#include <QString>

class DbStorage : public ContactStorage {
public:
    bool open(const QString& host, int port, const QString& name,
              const QString& user, const QString& password);
    std::vector<Contact> load() override;
    bool save(const std::vector<Contact>& contacts) override;
    bool loadFailed() const { return loadFailed_; }
    QString error() const { return error_; }

private:
    QSqlDatabase db_;
    QString error_;
    bool loadFailed_ = false;
};
