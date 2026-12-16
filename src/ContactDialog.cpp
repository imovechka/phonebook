#include "ContactDialog.h"
#include "Validator.h"
#include <QComboBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QPushButton>

ContactDialog::ContactDialog(const Contact& c, QWidget* parent)
    : QDialog(parent), contact_(c) {
    setWindowTitle("Контакт");
    resize(450, 450);
    QFormLayout* layout = new QFormLayout(this);

    const char* labels[] = {"Фамилия*", "Имя*", "Отчество", "Адрес",
                            "Дата рождения", "Email*"};
    const std::string values[] = {c.lastName, c.firstName, c.middleName,
                                  c.address, c.birthDate, c.email};
    for (int i = 0; i < 6; i++) {
        edits_[i] = new QLineEdit(QString::fromStdString(values[i]));
        layout->addRow(labels[i], edits_[i]);
    }
    edits_[4]->setPlaceholderText("ДД.ММ.ГГГГ");

    phones_ = new QTableWidget(0, 2);
    phones_->setHorizontalHeaderLabels({"Тип", "Номер"});
    phones_->horizontalHeader()->setStretchLastSection(true);
    layout->addRow("Телефоны*", phones_);
    for (const PhoneNumber& p : c.phones) addPhoneRow(p);
    if (c.phones.empty()) addPhoneRow({"рабочий", ""});

    QPushButton* addPhone = new QPushButton("Добавить номер");
    QPushButton* removePhone = new QPushButton("Удалить номер");
    layout->addRow(addPhone, removePhone);
    connect(addPhone, &QPushButton::clicked, this, [this] { addPhoneRow({"рабочий", ""}); });
    connect(removePhone, &QPushButton::clicked, this, [this] {
        phones_->removeRow(phones_->currentRow());
    });

    QDialogButtonBox* buttons =
        new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void ContactDialog::addPhoneRow(const PhoneNumber& p) {
    int row = phones_->rowCount();
    phones_->insertRow(row);
    QComboBox* type = new QComboBox;
    type->addItems({"рабочий", "домашний", "служебный"});
    type->setCurrentText(QString::fromStdString(p.type));
    phones_->setCellWidget(row, 0, type);
    // поле ввода прямо в ячейке: текст не теряется при нажатии OK
    phones_->setCellWidget(row, 1, new QLineEdit(QString::fromStdString(p.number)));
}

void ContactDialog::accept() {
    std::string v[6];
    for (int i = 0; i < 6; i++) v[i] = Validator::trim(edits_[i]->text().toStdString());
    v[5] = Validator::normalizeEmail(v[5]);

    QString error;
    if (!Validator::isName(v[0])) error = "Неверная фамилия";
    else if (!Validator::isName(v[1])) error = "Неверное имя";
    else if (!v[2].empty() && !Validator::isName(v[2])) error = "Неверное отчество";
    else if (!Validator::isAddress(v[3])) error = "В адресе нельзя использовать |";
    else if (!v[4].empty() && !Validator::isDate(v[4])) error = "Неверная дата рождения";
    else if (!Validator::isEmail(v[5])) error = "Неверный email";

    std::vector<PhoneNumber> phones;
    for (int row = 0; error.isEmpty() && row < phones_->rowCount(); row++) {
        QComboBox* type = (QComboBox*)phones_->cellWidget(row, 0);
        QLineEdit* edit = (QLineEdit*)phones_->cellWidget(row, 1);
        std::string number = Validator::trim(edit->text().toStdString());
        if (!Validator::isPhone(number)) error = "Неверный номер в строке " + QString::number(row + 1);
        else phones.push_back({type->currentText().toStdString(), number});
    }
    if (error.isEmpty() && phones.empty()) error = "Нужен хотя бы один номер";

    if (!error.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", error);
        return;
    }
    contact_ = {v[1], v[0], v[2], v[3], v[4], v[5], phones};
    QDialog::accept();
}
