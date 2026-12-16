#pragma once
#include <string>
#include <vector>

struct PhoneNumber {
    std::string type;    // рабочий, домашний, служебный
    std::string number;
};

struct Contact {
    std::string firstName;
    std::string lastName;
    std::string middleName;
    std::string address;
    std::string birthDate;   // ДД.ММ.ГГГГ
    std::string email;
    std::vector<PhoneNumber> phones;
};
