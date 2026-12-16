#include "Validator.h"
#include "Utf8.h"
#include <ctime>
#include <regex>

std::string Validator::trim(const std::string& s) {
    return std::regex_replace(s, std::regex("^\\s+|\\s+$"), "");
}

std::string Validator::normalizeEmail(const std::string& s) {
    // убираем пробелы по краям и вокруг @
    return std::regex_replace(trim(s), std::regex("\\s*@\\s*"), "@");
}

bool Validator::isName(const std::string& s) {
    // начинается с буквы, дальше буквы, цифры, пробел, дефис; в конце не дефис
    std::wregex pattern(L"[A-Za-zА-Яа-яЁё]([A-Za-zА-Яа-яЁё0-9 -]*[A-Za-zА-Яа-яЁё0-9])?");
    return std::regex_match(toWide(s), pattern);
}

bool Validator::isPhone(const std::string& s) {
    std::regex pattern("(\\+7|8)(\\d{10}|\\(\\d{3}\\)\\d{7}|\\(\\d{3}\\)\\d{3}-\\d{2}-\\d{2})");
    return std::regex_match(s, pattern);
}

bool Validator::isEmail(const std::string& s) {
    std::regex pattern("[A-Za-z0-9]+@[A-Za-z0-9]+(\\.[A-Za-z0-9]+)+");
    return std::regex_match(s, pattern);
}

bool Validator::isDate(const std::string& s) {
    std::smatch m;
    if (!std::regex_match(s, m, std::regex("(\\d{2})\\.(\\d{2})\\.(\\d{4})"))) return false;

    int day = std::stoi(m[1]);
    int month = std::stoi(m[2]);
    int year = std::stoi(m[3]);
    if (month < 1 || month > 12 || year < 1) return false;

    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
    if (leap) days[1] = 29;
    if (day < 1 || day > days[month - 1]) return false;

    // дата должна быть раньше сегодняшней
    time_t now = time(nullptr);
    tm* t = localtime(&now);
    int today = (t->tm_year + 1900) * 10000 + (t->tm_mon + 1) * 100 + t->tm_mday;
    return year * 10000 + month * 100 + day < today;
}

bool Validator::isAddress(const std::string& s) {
    // символ | занят как разделитель в файле
    return s.find('|') == std::string::npos;
}
