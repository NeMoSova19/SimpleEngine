#pragma once
#include <vector>
#include <xstring>
#include <sstream>
#include <fstream>

enum class Encoding {
    Error,
    ANSI,
    UTF8
};

extern std::ostream& operator << (std::ostream& os, Encoding const& e);
extern bool isUTF8(const std::vector<char>& bytes);
extern Encoding detectFileEncoding(const std::string& filePath);
