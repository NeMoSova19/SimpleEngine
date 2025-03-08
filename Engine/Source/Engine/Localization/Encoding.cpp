#include <Engine/Localization/Encoding.hpp>

std::ostream& operator << (std::ostream& os, Encoding const& e) {
    switch (e)
    {
    case Encoding::Error:
        return os << "Encoding::Error";
    case Encoding::ANSI:
        return os << "Encoding::ANSI";
    case Encoding::UTF8:
        return os << "Encoding::UTF8";
    }
    return os;
}

bool isUTF8(const std::vector<char>& bytes) {
    size_t i = 0;
    while (i < bytes.size()) {
        const unsigned char& c = bytes[i];

        /*
        0xF8 - 1111 1000
        0xF0 - 1111 0000
        0xE0 - 1110 0000
        0xC0 - 1100 0000
        0x80 - 1000 0000
        */

        if ((c & 0xE0) == 0xC0) {
            // 2 байта
            if (i + 1 >= bytes.size() || (bytes[i + 1] & 0xC0) != 0x80)
            {
                i += 1;
                continue;
            }
            return true; // ќбнаружена многобайтова€ последовательность UTF-8
        }
        else if ((c & 0xF0) == 0xE0) {
            // 3 байта
            if (i + 2 >= bytes.size() || (bytes[i + 1] & 0xC0) != 0x80 || (bytes[i + 2] & 0xC0) != 0x80)
            {
                i += 2;
                continue;
            }
            return true; // ќбнаружена многобайтова€ последовательность UTF-8
        }
        else if ((c & 0xF8) == 0xF0) {
            // 4 байта
            if (i + 3 >= bytes.size() || (bytes[i + 1] & 0xC0) != 0x80 || (bytes[i + 2] & 0xC0) != 0x80 || (bytes[i + 3] & 0xC0) != 0x80)
            {
                i += 3;
                continue;
            }
            return true; // ќбнаружена многобайтова€ последовательность UTF-8
        }
        i++;
    }
    return false; // ѕройден весь текст, многобайтовые последовательности не обнаружены
}

Encoding detectFileEncoding(const std::string& filePath) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file) Encoding::Error;

    // „итаем файл в вектор байтов
    std::vector<char> bytes((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    return isUTF8(bytes) ? Encoding::UTF8 : Encoding::ANSI;
}
