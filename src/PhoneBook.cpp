#include "PhoneBook.h"
#include "Utf8.h"
#include <algorithm>

static std::string getField(const Contact& c, Field field) {
    switch (field) {
        case Field::LastName:   return c.lastName;
        case Field::FirstName:  return c.firstName;
        case Field::MiddleName: return c.middleName;
        case Field::Address:    return c.address;
        case Field::BirthDate:  return c.birthDate;
        case Field::Email:      return c.email;
        case Field::Phone: {
            std::string all;
            for (const PhoneNumber& p : c.phones) all += p.number + " ";
            return all;
        }
    }
    return "";
}

// ДД.ММ.ГГГГ -> ГГГГММДД, чтобы даты сравнивались правильно
static std::string dateKey(const std::string& d) {
    if (d.size() != 10) return "";
    return d.substr(6, 4) + d.substr(3, 2) + d.substr(0, 2);
}

PhoneBook::PhoneBook(ContactStorage& storage) : storage_(storage) {
    contacts_ = storage_.load();
}

const std::vector<Contact>& PhoneBook::contacts() const {
    return contacts_;
}

bool PhoneBook::add(const Contact& c) {
    contacts_.push_back(c);
    return storage_.save(contacts_);
}

bool PhoneBook::edit(size_t index, const Contact& c) {
    if (index >= contacts_.size()) return false;
    contacts_[index] = c;
    return storage_.save(contacts_);
}

bool PhoneBook::remove(size_t index) {
    if (index >= contacts_.size()) return false;
    contacts_.erase(contacts_.begin() + index);
    return storage_.save(contacts_);
}

bool PhoneBook::sortBy(Field field) {
    std::sort(contacts_.begin(), contacts_.end(), [field](const Contact& a, const Contact& b) {
        if (field == Field::BirthDate) return dateKey(a.birthDate) < dateKey(b.birthDate);
        return toLower(getField(a, field)) < toLower(getField(b, field));
    });
    return storage_.save(contacts_);
}

std::vector<size_t> PhoneBook::search(const std::vector<std::pair<Field, std::string>>& filters) const {
    std::vector<size_t> found;
    for (size_t i = 0; i < contacts_.size(); i++) {
        bool ok = true;
        for (const auto& f : filters) {
            std::wstring value = toLower(getField(contacts_[i], f.first));
            if (value.find(toLower(f.second)) == std::wstring::npos) ok = false;
        }
        if (ok) found.push_back(i);
    }
    return found;
}
