#include "TextUtils.h"

#include <cstddef>

std::string normalizeText(const std::string& text) {
    std::string result;

    for (std::size_t i = 0; i < text.size();) {
        const unsigned char first = static_cast<unsigned char>(text[i]);

        if (first >= 'A' && first <= 'Z') {
            result += static_cast<char>(first + ('a' - 'A'));
            ++i;
        } else if (first == 0xD0 && i + 1 < text.size()) {
            const unsigned char second = static_cast<unsigned char>(text[i + 1]);

            if (second == 0x81) { // Ё -> ё
                result += static_cast<char>(0xD1);
                result += static_cast<char>(0x91);
            } else if (second >= 0x90 && second <= 0x9F) { // А-П -> а-п
                result += static_cast<char>(0xD0);
                result += static_cast<char>(second + 0x20);
            } else if (second >= 0xA0 && second <= 0xAF) { // Р-Я -> р-я
                result += static_cast<char>(0xD1);
                result += static_cast<char>(second - 0x20);
            } else {
                result += text[i];
                result += text[i + 1];
            }
            i += 2;
        } else {
            result += text[i];
            ++i;
        }
    }

    return result;
}

bool containsText(const std::string& text, const std::string& query) {
    return normalizeText(text).find(normalizeText(query)) != std::string::npos;
}
