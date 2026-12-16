#pragma once
#include "Contact.h"

// Интерфейс хранилища: в задаче 2 здесь же появится база данных
class ContactStorage {
public:
    virtual ~ContactStorage() {}
    virtual std::vector<Contact> load() = 0;
    virtual bool save(const std::vector<Contact>& contacts) = 0;
};
