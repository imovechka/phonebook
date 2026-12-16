#include "Utf8.h"

std::wstring toWide(const std::string& s) {
    std::wstring result;
    size_t i = 0;
    while (i < s.size()) {
        unsigned char c = (unsigned char)s[i];
        int extra = 0;
        unsigned int code = c;
        if (c >= 0xF0)      { extra = 3; code = c & 0x07; }
        else if (c >= 0xE0) { extra = 2; code = c & 0x0F; }
        else if (c >= 0xC0) { extra = 1; code = c & 0x1F; }
        i++;
        for (int k = 0; k < extra && i < s.size(); k++, i++) {
            code = (code << 6) | ((unsigned char)s[i] & 0x3F);
        }
        result += (wchar_t)code;
    }
    return result;
}

std::wstring toLower(const std::string& s) {
    std::wstring w = toWide(s);
    for (size_t i = 0; i < w.size(); i++) {
        if (w[i] >= L'A' && w[i] <= L'Z') w[i] += 32;
        else if (w[i] >= L'А' && w[i] <= L'Я') w[i] += 32;
        else if (w[i] == L'Ё') w[i] = L'ё';
    }
    return w;
}
