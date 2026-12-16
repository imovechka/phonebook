#include "FileStorage.h"
#include <fstream>
#include <sstream>

// Одна строка файла - один контакт:
// Фамилия|Имя|Отчество|адрес|дата|email|тип:номер;тип:номер

FileStorage::FileStorage(const std::string& fileName) : fileName_(fileName) {}

std::vector<Contact> FileStorage::load() {
    std::vector<Contact> contacts;
    std::ifstream in(fileName_);
    std::string line;

    while (std::getline(in, line)) {
        std::stringstream ss(line);
        Contact c;
        std::string phones;
        std::getline(ss, c.lastName, '|');
        std::getline(ss, c.firstName, '|');
        std::getline(ss, c.middleName, '|');
        std::getline(ss, c.address, '|');
        std::getline(ss, c.birthDate, '|');
        std::getline(ss, c.email, '|');
        std::getline(ss, phones);

        std::stringstream ps(phones);
        std::string item;
        while (std::getline(ps, item, ';')) {
            size_t pos = item.find(':');
            if (pos != std::string::npos) {
                c.phones.push_back({item.substr(0, pos), item.substr(pos + 1)});
            }
        }
        if (!c.phones.empty()) contacts.push_back(c);
    }
    return contacts;
}

bool FileStorage::save(const std::vector<Contact>& contacts) {
    std::ofstream out(fileName_);
    if (!out) return false;

    for (const Contact& c : contacts) {
        out << c.lastName << '|' << c.firstName << '|' << c.middleName << '|'
            << c.address << '|' << c.birthDate << '|' << c.email << '|';
        for (size_t i = 0; i < c.phones.size(); i++) {
            if (i > 0) out << ';';
            out << c.phones[i].type << ':' << c.phones[i].number;
        }
        out << '\n';
    }
    return (bool)out;
}
