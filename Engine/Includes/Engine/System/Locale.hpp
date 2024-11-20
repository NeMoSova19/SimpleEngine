#pragma once
#include <xstring>
#include <xlocale>
#include <xiosbase>

struct Locale {

    enum type {
        standart,
        ru_win1251,
        en_win1251,
        ru_utf8,
        en_utf8,
        win1251,
        utf8,
    };

    static std::locale GetLocale(type _type);

    static void SetGlobalLocale(type _type);

    static void SetLocale(std::ios_base& ios, type _type);

    static std::locale GetLocale(std::ios_base& ios);

    static std::string GetStringLocale(std::ios_base& ios);

    static std::string GetStringLocale(type _type);
};