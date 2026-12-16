#pragma once
#include <string>

// Перевод UTF-8 в wstring, чтобы русская буква была одним символом
std::wstring toWide(const std::string& s);

// Строка в нижнем регистре (латиница и русские буквы)
std::wstring toLower(const std::string& s);
