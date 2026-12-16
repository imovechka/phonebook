#pragma once
#include "ContactStorage.h"

enum class Field { LastName, FirstName, MiddleName, Address, BirthDate, Email, Phone };

class PhoneBook {
public:
    PhoneBook(ContactStorage& storage);

    const std::vector<Contact>& contacts() const;
    bool add(const Contact& c);
    bool edit(size_t index, const Contact& c);
    bool remove(size_t index);
    bool sortBy(Field field);

    // filters: пары "поле - подстрока", должны совпасть все
    std::vector<size_t> search(const std::vector<std::pair<Field, std::string>>& filters) const;

private:
    ContactStorage& storage_;
    std::vector<Contact> contacts_;
};
