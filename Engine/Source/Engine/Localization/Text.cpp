#include <Engine/Localization/Text.hpp>
#include <Engine/Localization/MultyText.hpp>


Text::Text(const MultyText& txt)
{
	m_string = _to_ANSI(txt.m_string);
}

Text::operator std::string() const
{
	return m_string;
}

Text Text::substr(size_t pos, size_t len) const
{
	return Text(m_string.substr(pos, len));
}

size_t Text::find(const Text& str, size_t pos) const
{
	return m_string.find(str, pos);
}

size_t Text::rfind(const Text& str) const
{
	return m_string.rfind(str);
}

void Text::replace(size_t pos, size_t len, const Text& str)
{
	m_string.replace(pos, len, str);
}

bool Text::starts_with(const Text& str) const
{
	return m_string.starts_with(str.m_string);
}

bool Text::ends_with(const Text& str) const
{
	return m_string.ends_with(str.m_string);
}

void Text::clear()
{
	m_string.clear();
}

bool Text::empty() const
{
	return m_string.empty();
}

size_t Text::size() const
{
	return m_string.size();
}

char Text::at(size_t ind) const
{
	return m_string.at(ind);
}

const char& Text::operator[](size_t ind) const
{
	return m_string[ind];
}
char& Text::operator[](size_t ind)
{
	return m_string[ind];
}

char& Text::front()
{
	return m_string.front();
}

char& Text::back()
{
	return m_string.back();
}

void Text::push_back(char ch)
{
	m_string.push_back(ch);
}

void Text::pop_back()
{
	m_string.pop_back();
}

void Text::resize(size_t newSize, char fill)
{
	m_string.resize(newSize, fill);
}

void Text::swap(Text& other)
{
	m_string.swap(other.m_string);
}

void Text::append(const Text& str)
{
	m_string.append(str);
}

int Text::compare(const Text& str) const
{
	return m_string.compare(str.m_string);
}

Text Text::operator+(const Text& other) const
{
	return Text(m_string + other.m_string);
}

Text& Text::operator+=(const Text& other)
{
	m_string += other.m_string;
	return *this;
}

bool Text::operator==(const Text& other) const
{
	return m_string == other.m_string;
}

bool Text::operator!=(const Text& other) const
{
	return m_string != other.m_string;
}

bool Text::operator<(const Text& other) const
{
	return m_string < other.m_string;
}


std::ostream& operator<<(std::ostream& os, const Text& text) {
	return os << text.m_string;
}

std::basic_ostream<char8_t>& operator<<(std::basic_ostream<char8_t>& wos, const Text& text) {
	return wos << _to_UTF8(text.m_string);
}

std::istream& operator>>(std::istream& is, Text& text) {
	return is >> text.m_string;
}

std::basic_istream<char8_t>& operator>>(std::basic_istream<char8_t>& wis, Text& text) {
	std::basic_string<char8_t> temp;
	wis >> temp;
	text.m_string = _to_ANSI(temp);
	return wis;
}