#include "MainWindow.h"
#include "ContactDialog.h"
#include "Utf8.h"
#include <QGridLayout>
#include <QHeaderView>
#include <QLabel>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>
#include <algorithm>

static const char* FIELD_NAMES[] = {"Фамилия", "Имя", "Отчество", "Адрес",
                                    "Дата рождения", "Email", "Телефоны"};

// Ячейка таблицы со своим ключом сортировки (нужно для дат)
class Item : public QTableWidgetItem {
public:
    Item(const QString& text, const QString& key) : QTableWidgetItem(text) {
        setData(Qt::UserRole + 1, key);
    }
    bool operator<(const QTableWidgetItem& other) const override {
        return data(Qt::UserRole + 1).toString() < other.data(Qt::UserRole + 1).toString();
    }
};

MainWindow::MainWindow(PhoneBook& book) : book_(book) {
    setWindowTitle("Телефонный справочник");
    resize(1100, 500);
    QWidget* central = new QWidget;
    setCentralWidget(central);
    QVBoxLayout* layout = new QVBoxLayout(central);

    // поля поиска: можно заполнить несколько сразу
    layout->addWidget(new QLabel("Поиск:"));
    QGridLayout* grid = new QGridLayout;
    for (int i = 0; i < 7; i++) {
        search_[i] = new QLineEdit;
        search_[i]->setPlaceholderText(FIELD_NAMES[i]);
        grid->addWidget(search_[i], i / 4, i % 4);
        connect(search_[i], &QLineEdit::textChanged, this, [this] { applySearch(); });
    }
    layout->addLayout(grid);

    table_ = new QTableWidget(0, 7);
    QStringList headers;
    for (const char* name : FIELD_NAMES) headers << name;
    table_->setHorizontalHeaderLabels(headers);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    layout->addWidget(table_);

    QHBoxLayout* buttons = new QHBoxLayout;
    QPushButton* add = new QPushButton("Добавить");
    QPushButton* edit = new QPushButton("Изменить");
    QPushButton* remove = new QPushButton("Удалить");
    buttons->addWidget(add);
    buttons->addWidget(edit);
    buttons->addWidget(remove);
    buttons->addStretch();
    layout->addLayout(buttons);

    connect(add, &QPushButton::clicked, this, [this] { addContact(); });
    connect(edit, &QPushButton::clicked, this, [this] { editContact(); });
    connect(remove, &QPushButton::clicked, this, [this] { removeContact(); });
    connect(table_, &QTableWidget::cellDoubleClicked, this, [this] { editContact(); });

    refresh();
}

void MainWindow::refresh() {
    table_->setSortingEnabled(false);
    table_->setRowCount(0);
    for (size_t i = 0; i < book_.contacts().size(); i++) {
        const Contact& c = book_.contacts()[i];
        QString phones;
        for (const PhoneNumber& p : c.phones) {
            if (!phones.isEmpty()) phones += "; ";
            phones += QString::fromStdString(p.type + " " + p.number);
        }
        const std::string values[] = {c.lastName, c.firstName, c.middleName,
                                      c.address, c.birthDate, c.email};
        int row = table_->rowCount();
        table_->insertRow(row);
        for (int col = 0; col < 7; col++) {
            QString text = col < 6 ? QString::fromStdString(values[col]) : phones;
            QString key = text.toLower();
            if (col == 4 && text.size() == 10) key = text.mid(6, 4) + text.mid(3, 2) + text.left(2);
            Item* item = new Item(text, key);
            item->setData(Qt::UserRole, (int)i);
            table_->setItem(row, col, item);
        }
    }
    // сортировка по щелчку на заголовке столбца
    table_->setSortingEnabled(true);
    applySearch();
}

void MainWindow::applySearch() {
    std::vector<std::pair<Field, std::string>> filters;
    for (int i = 0; i < 7; i++) {
        std::string s = search_[i]->text().trimmed().toStdString();
        if (!s.empty()) filters.push_back({(Field)i, s});
    }
    std::vector<size_t> found = book_.search(filters);
    for (int row = 0; row < table_->rowCount(); row++) {
        size_t index = table_->item(row, 0)->data(Qt::UserRole).toInt();
        bool visible = std::find(found.begin(), found.end(), index) != found.end();
        table_->setRowHidden(row, !visible);
    }
}

int MainWindow::selectedIndex() {
    int row = table_->currentRow();
    if (row < 0 || table_->isRowHidden(row)) {
        QMessageBox::information(this, "Справочник", "Сначала выберите строку");
        return -1;
    }
    return table_->item(row, 0)->data(Qt::UserRole).toInt();
}

void MainWindow::showSaveError() {
    QMessageBox::critical(this, "Ошибка", "Не удалось сохранить данные");
}

void MainWindow::addContact() {
    ContactDialog dialog(Contact(), this);
    if (dialog.exec() != QDialog::Accepted) return;
    if (!book_.add(dialog.contact())) showSaveError();
    refresh();
}

void MainWindow::editContact() {
    int index = selectedIndex();
    if (index < 0) return;
    ContactDialog dialog(book_.contacts()[index], this);
    if (dialog.exec() != QDialog::Accepted) return;
    if (!book_.edit(index, dialog.contact())) showSaveError();
    refresh();
}

void MainWindow::removeContact() {
    int index = selectedIndex();
    if (index < 0) return;
    if (QMessageBox::question(this, "Удаление", "Удалить контакт?") != QMessageBox::Yes) return;
    if (!book_.remove(index)) showSaveError();
    refresh();
}
