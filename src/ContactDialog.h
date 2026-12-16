#pragma once
#include "Contact.h"
#include <QDialog>
#include <QLineEdit>
#include <QTableWidget>

// Окно добавления и изменения контакта
class ContactDialog : public QDialog {
public:
    ContactDialog(const Contact& c, QWidget* parent);
    Contact contact() const { return contact_; }
    void accept() override;   // проверка данных перед закрытием

private:
    void addPhoneRow(const PhoneNumber& p);

    Contact contact_;
    QLineEdit* edits_[6];
    QTableWidget* phones_;
};
