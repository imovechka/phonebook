#pragma once
#include "PhoneBook.h"
#include <QLineEdit>
#include <QMainWindow>
#include <QTableWidget>

class MainWindow : public QMainWindow {
public:
    MainWindow(PhoneBook& book);

private:
    void refresh();          // заново заполнить таблицу
    void applySearch();      // скрыть неподходящие строки
    int selectedIndex();     // номер контакта или -1
    void addContact();
    void editContact();
    void removeContact();
    void showSaveError();

    PhoneBook& book_;
    QTableWidget* table_;
    QLineEdit* search_[7];
};
