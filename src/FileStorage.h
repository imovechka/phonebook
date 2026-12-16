#pragma once
#include "ContactStorage.h"

class FileStorage : public ContactStorage {
public:
    FileStorage(const std::string& fileName);
    std::vector<Contact> load() override;
    bool save(const std::vector<Contact>& contacts) override;

private:
    std::string fileName_;
};
