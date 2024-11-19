#pragma once
#include <string>
#include <ostream>
#include <istream>

extern std::basic_string<char>     UTF8_to_ANSI(std::basic_string_view<char8_t>  from);
extern std::basic_string<char>     UTF16_to_ANSI(std::basic_string_view<char16_t> from);
extern std::basic_string<char>     UTF32_to_ANSI(std::basic_string_view<char32_t> from);
extern std::basic_string<char>     UTF16_to_ANSI(std::basic_string_view<wchar_t>  from);

extern std::basic_string<char8_t>  ANSI_to_UTF8(std::basic_string_view<char>     from);
extern std::basic_string<char8_t>  UTF16_to_UTF8(std::basic_string_view<char16_t> from);
extern std::basic_string<char8_t>  UTF32_to_UTF8(std::basic_string_view<char32_t> from);
extern std::basic_string<char8_t>  UTF16_to_UTF8(std::basic_string_view<wchar_t>  from);

extern std::basic_string<char16_t> ANSI_to_UTF16(std::basic_string_view<char>     from);
extern std::basic_string<wchar_t>  ANSI_to_Wchar(std::basic_string_view<char>     from);
extern std::basic_string<char16_t> UTF8_to_UTF16(std::basic_string_view<char8_t>  from);
extern std::basic_string<char16_t> UTF32_to_UTF16(std::basic_string_view<char32_t> from);

extern std::basic_string<char32_t> ANSI_to_UTF32(std::basic_string_view<char>     from);
extern std::basic_string<char32_t> UTF8_to_UTF32(std::basic_string_view<char8_t>  from);
extern std::basic_string<char32_t> UTF16_to_UTF32(std::basic_string_view<char16_t> from);
extern std::basic_string<char32_t> UTF16_to_UTF32(std::basic_string_view<wchar_t>  from);