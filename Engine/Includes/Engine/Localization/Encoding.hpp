#pragma once
#include <vector>
#include <xstring>
#include <sstream>
#include <fstream>
#include <Engine/Settings.hpp>

enum class Encoding {
    Error,
    ANSI,
    UTF8
};

extern ENCODING_API std::ostream& operator << (std::ostream& os, Encoding const& e);
extern ENCODING_API bool isUTF8(const std::vector<char>& bytes);
extern ENCODING_API Encoding detectFileEncoding(const std::string& filePath);
