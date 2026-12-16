#include "FileStorage.h"
#include "PhoneBook.h"
#include "Validator.h"
#include <cstdlib>
#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

using std::cout;
using std::string;

// Чтение строки в UTF-8 (в Windows иначе ломаются русские буквы)
static string readLine() {
    string s;
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(h, &mode)) {
        wchar_t wide[512];
        DWORD count = 0;
        if (!ReadConsoleW(h, wide, 511, &count, nullptr) || count == 0) exit(0);
        while (count > 0 && (wide[count - 1] == L'\n' || wide[count - 1] == L'\r')) count--;
        char utf[2048];
        int len = WideCharToMultiByte(CP_UTF8, 0, wide, count, utf, sizeof(utf), nullptr, nullptr);
        return string(utf, len);
    }
#endif
    if (!std::getline(std::cin, s)) exit(0);
    return s;
}

static int readNumber(const string& prompt) {
    cout << prompt << std::flush;
    return atoi(readLine().c_str());
}

// Спрашивает, пока не введут правильно. Пустой ввод оставляет old,
// "-" очищает необязательное поле.
static string ask(const string& prompt, bool (*check)(const string&),
                  bool required, const string& old) {
    while (true) {
        cout << prompt;
        if (!old.empty()) cout << " [" << old << "]";
        cout << ": " << std::flush;

        string s = Validator::trim(readLine());
        if (check == Validator::isEmail) s = Validator::normalizeEmail(s);

        if (s == "-" && !required) return "";

        if (s.empty()) {
            if (!old.empty()) return old;
            if (!required) return "";
            cout << "Это поле обязательно\n";
        } else if (check(s)) {
            return s;
        } else {
            cout << "Неверный формат\n";
        }
    }
}

static PhoneNumber askPhone() {
    const char* types[] = {"рабочий", "домашний", "служебный"};
    int t = readNumber("Тип (1 - рабочий, 2 - домашний, 3 - служебный): ");
    if (t < 1 || t > 3) t = 1;
    return {types[t - 1], ask("Номер", Validator::isPhone, true, "")};
}

static Contact askContact(Contact c) {
    cout << "Enter - оставить как есть, \"-\" - очистить необязательное поле\n";
    c.lastName = ask("Фамилия", Validator::isName, true, c.lastName);
    c.firstName = ask("Имя", Validator::isName, true, c.firstName);
    c.middleName = ask("Отчество", Validator::isName, false, c.middleName);
    c.address = ask("Адрес", Validator::isAddress, false, c.address);
    c.birthDate = ask("Дата рождения (ДД.ММ.ГГГГ)", Validator::isDate, false, c.birthDate);
    c.email = ask("Email", Validator::isEmail, true, c.email);

    // старые номера можно оставить, изменить или удалить
    std::vector<PhoneNumber> phones;
    for (const PhoneNumber& p : c.phones) {
        cout << p.type << " " << p.number << "\n";
        int action = readNumber("1 - оставить, 2 - заменить, 3 - удалить: ");
        if (action == 2) phones.push_back(askPhone());
        else if (action != 3) phones.push_back(p);
    }
    while (phones.empty() || readNumber("Добавить ещё номер? (1 - да, 0 - нет): ") == 1) {
        phones.push_back(askPhone());
    }
    c.phones = phones;
    return c;
}

static void print(size_t i, const Contact& c) {
    cout << i + 1 << ". " << c.lastName << " " << c.firstName << " " << c.middleName
         << " | " << c.address << " | " << c.birthDate << " | " << c.email;
    for (const PhoneNumber& p : c.phones) cout << " | " << p.type << " " << p.number;
    cout << "\n";
}

static const char* FIELD_NAMES[] = {"Фамилия", "Имя", "Отчество", "Адрес",
                                    "Дата рождения", "Email", "Телефон"};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    FileStorage storage("contacts.txt");
    PhoneBook book(storage);

    while (true) {
        cout << "\n1 - список, 2 - добавить, 3 - изменить, 4 - удалить, "
                "5 - сортировать, 6 - поиск, 0 - выход\n";
        int cmd = readNumber("> ");
        size_t count = book.contacts().size();

        if (cmd == 0) break;
        if (cmd == 1) {
            if (count == 0) cout << "Справочник пуст\n";
            for (size_t i = 0; i < count; i++) print(i, book.contacts()[i]);
        } else if (cmd == 2) {
            if (!book.add(askContact(Contact()))) cout << "Ошибка записи\n";
        } else if (cmd == 3 || cmd == 4) {
            int n = readNumber("Номер записи: ");
            if (n < 1 || n > (int)count) {
                cout << "Нет такой записи\n";
            } else if (cmd == 3) {
                if (!book.edit(n - 1, askContact(book.contacts()[n - 1]))) cout << "Ошибка записи\n";
            } else {
                if (!book.remove(n - 1)) cout << "Ошибка записи\n";
            }
        } else if (cmd == 5) {
            for (int i = 0; i < 7; i++) cout << i + 1 << " - " << FIELD_NAMES[i] << "\n";
            int f = readNumber("Поле: ");
            if (f >= 1 && f <= 7 && !book.sortBy((Field)(f - 1))) cout << "Ошибка записи\n";
        } else if (cmd == 6) {
            cout << "Заполните нужные поля, остальные пропустите (Enter)\n";
            std::vector<std::pair<Field, string>> filters;
            for (int i = 0; i < 7; i++) {
                cout << FIELD_NAMES[i] << ": " << std::flush;
                string s = Validator::trim(readLine());
                if (!s.empty()) filters.push_back({(Field)i, s});
            }
            std::vector<size_t> found = book.search(filters);
            if (found.empty()) cout << "Ничего не найдено\n";
            for (size_t i : found) print(i, book.contacts()[i]);
        }
    }
    return 0;
}
