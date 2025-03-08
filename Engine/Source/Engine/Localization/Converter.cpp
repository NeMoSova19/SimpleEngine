#include <Engine/Localization/Converter.hpp>
#include <UTF/utf8.h>
#include <Windows.h>

std::basic_string<char8_t>  _to_UTF8(std::basic_string_view<char8_t> from) { return from.data(); }

std::basic_string<char> _to_ANSI(std::basic_string_view<char8_t> from)
{
    return _to_ANSI(_to_UTF16(from));
}

std::basic_string<char> _to_ANSI(std::basic_string_view<char16_t> from)
{
    DWORD dwNum = ::WideCharToMultiByte(CP_ACP, NULL, (const wchar_t*)from.data(), -1, NULL, 0, NULL, FALSE);

    std::basic_string<char> szDst(dwNum, 0);
    ::WideCharToMultiByte(CP_ACP, NULL, (const wchar_t*)from.data(), -1, szDst.data(), dwNum, NULL, FALSE);
    if (!szDst.empty() && szDst[dwNum - 1] == 0) szDst.erase(dwNum - 1);
    return szDst;
}

std::basic_string<char> _to_ANSI(std::basic_string_view<wchar_t> from)
{
    DWORD dwNum = ::WideCharToMultiByte(CP_ACP, NULL, (const wchar_t*)from.data(), -1, NULL, 0, NULL, FALSE);

    std::basic_string<char> szDst(dwNum, 0);
    ::WideCharToMultiByte(CP_ACP, NULL, (const wchar_t*)from.data(), -1, szDst.data(), dwNum, NULL, FALSE);
    if (!szDst.empty() && szDst[dwNum - 1] == 0) szDst.erase(dwNum - 1);
    return szDst;
}

std::basic_string<char> _to_ANSI(std::basic_string_view<char32_t> from)
{
    return _to_ANSI(_to_UTF16(from));
}

std::basic_string<char8_t> _to_UTF8(std::basic_string_view<char> from)
{
    return _to_UTF8(_to_UTF16(from));
}

std::basic_string<char8_t> _to_UTF8(std::basic_string_view<char16_t> from)
{
    DWORD dwNum = ::WideCharToMultiByte(CP_UTF8, NULL, (const wchar_t*)from.data(), -1, NULL, 0, NULL, FALSE);

    std::basic_string<char8_t> szDst(dwNum, 0);
    ::WideCharToMultiByte(CP_UTF8, NULL, (const wchar_t*)from.data(), -1, (char*)szDst.data(), dwNum, NULL, FALSE);
    return szDst;
}

std::basic_string<char8_t> _to_UTF8(std::basic_string_view<wchar_t> from)
{
    DWORD dwNum = ::WideCharToMultiByte(CP_UTF8, NULL, (const wchar_t*)from.data(), -1, NULL, 0, NULL, FALSE);

    std::basic_string<char8_t> szDst(dwNum, 0);
    ::WideCharToMultiByte(CP_UTF8, NULL, (const wchar_t*)from.data(), -1, (char*)szDst.data(), dwNum, NULL, FALSE);
    return szDst;
}

std::basic_string<char8_t> _to_UTF8(std::basic_string_view<char32_t> from)
{
    return utf8::utf32tou8(from);
}

std::basic_string<char16_t> _to_UTF16(std::basic_string_view<char> from)
{
    int wcsLen = ::MultiByteToWideChar(CP_ACP, NULL, (const char*)from.data(), (int)from.size(), NULL, 0);

    std::basic_string<char16_t> wszString(wcsLen, 0);
    ::MultiByteToWideChar(CP_ACP, NULL, (const char*)from.data(), (int)from.size(), (wchar_t*)wszString.data(), wcsLen);
    if (!wszString.empty() && wszString[wcsLen - 1] == 0) wszString.erase(wcsLen - 1);
    return wszString;
}

std::basic_string<wchar_t> _to_Wchar(std::basic_string_view<char> from)
{
    int wcsLen = ::MultiByteToWideChar(CP_ACP, NULL, (const char*)from.data(), (int)from.size(), NULL, 0);

    std::basic_string<wchar_t> wszString(wcsLen, 0);
    ::MultiByteToWideChar(CP_ACP, NULL, (const char*)from.data(), (int)from.size(), (wchar_t*)wszString.data(), wcsLen);
    if (!wszString.empty() && wszString[wcsLen - 1] == 0) wszString.erase(wcsLen - 1);
    return wszString;
}

std::basic_string<wchar_t> _to_Wchar(std::basic_string_view<char8_t> from)
{
    int wcsLen = ::MultiByteToWideChar(CP_UTF8, NULL, (const char*)from.data(), (int)from.size(), NULL, 0);

    std::basic_string<wchar_t> wszString(wcsLen, 0);
    ::MultiByteToWideChar(CP_UTF8, NULL, (const char*)from.data(), (int)from.size(), (wchar_t*)wszString.data(), wcsLen);
    if (!wszString.empty() && wszString[wcsLen - 1] == 0) wszString.erase(wcsLen - 1);
    return wszString;
}

std::basic_string<char16_t> _to_UTF16(std::basic_string_view<char8_t> from)
{
    return utf8::utf8to16(from);
}

std::basic_string<char16_t> _to_UTF16(std::basic_string_view<char32_t> from)
{
    return utf8::utf8to16(utf8::utf32tou8(from));
}

std::basic_string<char32_t> _to_UTF32(std::basic_string_view<char> from)
{
    return _to_UTF32(_to_UTF16(from));
}

std::basic_string<char32_t> _to_UTF32(std::basic_string_view<char8_t> from)
{
    return utf8::utf8to32(from);
}

std::basic_string<char32_t> _to_UTF32(std::basic_string_view<char16_t> from)
{
    return utf8::utf8to32(utf8::utf16to8(from));
}

std::basic_string<char32_t> _to_UTF32(std::basic_string_view<wchar_t> from)
{
    return utf8::utf8to32(utf8::utf16to8(std::basic_string_view<char16_t>((const char16_t*)from.data())));
}