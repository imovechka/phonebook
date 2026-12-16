#pragma once
#include <string>

class Validator {
public:
    static std::string trim(const std::string& s);
    static std::string normalizeEmail(const std::string& s);
    static bool isName(const std::string& s);
    static bool isPhone(const std::string& s);
    static bool isEmail(const std::string& s);
    static bool isDate(const std::string& s);
    static bool isAddress(const std::string& s);
};
