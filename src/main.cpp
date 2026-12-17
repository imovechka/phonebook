#include "DbStorage.h"
#include "FileStorage.h"
#include "MainWindow.h"
#include <QApplication>
#include <QFile>
#include <QMessageBox>
#include <QSettings>
#include <memory>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    if (!QFile::exists("config.ini")) {
        QMessageBox::critical(nullptr, "Ошибка", "Не найден config.ini в текущей папке");
        return 1;
    }
    QSettings config("config.ini", QSettings::IniFormat);
    QString type = config.value("storage/type", "file").toString();

    // выбор хранилища по конфигурационному файлу
    std::unique_ptr<ContactStorage> storage;
    DbStorage* db = nullptr;
    if (type == "db") {
        db = new DbStorage;
        storage.reset(db);
        if (!db->open(config.value("database/host").toString(),
                      config.value("database/port", 5432).toInt(),
                      config.value("database/name").toString(),
                      config.value("database/user").toString(),
                      config.value("database/password").toString())) {
            QMessageBox::critical(nullptr, "Нет подключения к базе", db->error());
            return 1;
        }
    } else if (type == "file") {
        storage.reset(new FileStorage(
            config.value("storage/file", "contacts.txt").toString().toStdString()));
    } else {
        QMessageBox::critical(nullptr, "Ошибка", "storage/type должен быть file или db");
        return 1;
    }

    PhoneBook book(*storage);
    if (db && db->loadFailed()) {
        QMessageBox::critical(nullptr, "Ошибка чтения базы", db->error());
        return 1;
    }
    MainWindow window(book);
    window.show();
    return app.exec();
}
