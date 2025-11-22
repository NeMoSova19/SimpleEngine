#pragma once
#include <string>
#include <ostream>
#include <istream>
#include <Engine/Settings.hpp>


extern ENCODING_API std::basic_string<char>     _to_ANSI(std::basic_string_view<char8_t>  from);
extern ENCODING_API std::basic_string<char>     _to_ANSI(std::basic_string_view<char16_t> from);
extern ENCODING_API std::basic_string<char>     _to_ANSI(std::basic_string_view<char32_t> from);
extern ENCODING_API std::basic_string<char>     _to_ANSI(std::basic_string_view<wchar_t>  from);

extern ENCODING_API std::basic_string<char8_t>  _to_UTF8(std::basic_string_view<char8_t>  from);
extern ENCODING_API std::basic_string<char8_t>  _to_UTF8(std::basic_string_view<char>     from);
extern ENCODING_API std::basic_string<char8_t>  _to_UTF8(std::basic_string_view<char16_t> from);
extern ENCODING_API std::basic_string<char8_t>  _to_UTF8(std::basic_string_view<char32_t> from);
extern ENCODING_API std::basic_string<char8_t>  _to_UTF8(std::basic_string_view<wchar_t>  from);

extern ENCODING_API std::basic_string<char16_t> _to_UTF16(std::basic_string_view<char>     from);
extern ENCODING_API std::basic_string<char16_t> _to_UTF16(std::basic_string_view<char8_t>  from);
extern ENCODING_API std::basic_string<char16_t> _to_UTF16(std::basic_string_view<char32_t> from);

extern ENCODING_API std::basic_string<wchar_t>  _to_Wchar(std::basic_string_view<char>     from);
extern ENCODING_API std::basic_string<wchar_t>  _to_Wchar(std::basic_string_view<char8_t>  from);

extern ENCODING_API std::basic_string<char32_t> _to_UTF32(std::basic_string_view<char>     from);
extern ENCODING_API std::basic_string<char32_t> _to_UTF32(std::basic_string_view<char8_t>  from);
extern ENCODING_API std::basic_string<char32_t> _to_UTF32(std::basic_string_view<char16_t> from);
extern ENCODING_API std::basic_string<char32_t> _to_UTF32(std::basic_string_view<wchar_t>  from);