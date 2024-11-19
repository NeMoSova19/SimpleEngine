#include <Engine/System/MultyText.hpp>
#include <Engine/System/Text.hpp>


// Перегрузка операторов ввода/вывода
std::basic_ostream<char8_t>& operator<<(std::basic_ostream<char8_t>& wos, const MultyText& text) {
    return wos << UTF32_to_UTF8(text.m_string);
}

std::basic_ostream<char32_t>& operator<<(std::basic_ostream<char32_t>& wos, const MultyText& text) {
    return wos << text.m_string;
}

std::basic_istream<char8_t>& operator>>(std::basic_istream<char8_t>& wis, MultyText& text) {
    std::basic_string<char8_t> temp;
    wis >> temp;
    text.m_string = UTF8_to_UTF32(temp);
    return wis;
}

std::basic_istream<char32_t>& operator>>(std::basic_istream<char32_t>& wis, MultyText& text) {
    return wis >> text.m_string;
}

MultyText::MultyText(const Text& str)
{
    m_string = ANSI_to_UTF32(str.m_string);
}

MultyText::operator std::u32string() const
{
    return m_string;
}
MultyText MultyText::substr(size_t pos, size_t len) const
{
    return MultyText(m_string.substr(pos, len));
}

size_t MultyText::find(const MultyText& str, size_t pos) const
{
    return m_string.find(str, pos);
}

void MultyText::replace(size_t pos, size_t len, const MultyText& str)
{
    m_string.replace(pos, len, str);
}

bool MultyText::starts_with(const MultyText& str) const
{
    return m_string.starts_with(str.m_string);
}

bool MultyText::ends_with(const MultyText& str) const
{
    return m_string.ends_with(str.m_string);
}

void MultyText::clear()
{
    m_string.clear();
}

bool MultyText::empty() const
{
    return m_string.empty();
}

size_t MultyText::size() const
{
    return m_string.size();
}

char32_t MultyText::at(size_t ind) const
{
    return m_string.at(ind);
}

const char32_t& MultyText::operator[](size_t ind) const
{
    return m_string[ind];
}
char32_t& MultyText::operator[](size_t ind)
{
    return m_string[ind];
}

char32_t& MultyText::front()
{
    return m_string.front();
}

char32_t& MultyText::back()
{
    return m_string.back();
}

void MultyText::push_back(char32_t ch)
{
    m_string.push_back(ch);
}

void MultyText::pop_back()
{
    m_string.pop_back();
}

void MultyText::resize(size_t newSize, char32_t fill)
{
    m_string.resize(newSize, fill);
}

void MultyText::swap(MultyText& other)
{
    m_string.swap(other.m_string);
}

void MultyText::append(const MultyText& str)
{
    m_string.append(str);
}

int MultyText::compare(const MultyText& str) const
{
    return m_string.compare(str.m_string);
}

MultyText MultyText::operator+(const MultyText& other) const
{
    return MultyText(m_string + other.m_string);
}

MultyText& MultyText::operator+=(const MultyText& other)
{
    m_string += other.m_string;
    return *this;
}

bool MultyText::operator==(const MultyText& other) const
{
    return m_string == other.m_string;
}

bool MultyText::operator!=(const MultyText& other) const
{
    return m_string != other.m_string;
}