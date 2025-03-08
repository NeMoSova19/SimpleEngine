#include <Engine/Localization/Locale.hpp>


std::locale Locale::GetLocale(type _type, std::locale::category _cat) {
    switch (_type)
    {
    case Locale::standart:
        return std::locale("C", _cat);
    case Locale::ru_win1251:
        return std::locale("Russian_Russia.1251", _cat);
    case Locale::en_win1251:
        return std::locale("English_United States.1251", _cat);
    case Locale::ru_utf8:
        return std::locale("ru_RU.UTF-8", _cat);
    case Locale::en_utf8:
        return std::locale("en_US.UTF-8", _cat);
    case Locale::win1251:
        return std::locale(".1251", _cat);
    case Locale::utf8:
        return std::locale(".UTF-8", _cat);
    }
    return std::locale("C", _cat);
}

void Locale::SetGlobalLocale(type _type, std::locale::category _cat) {
    std::locale::global(GetLocale(_type, _cat));
}

void Locale::SetLocale(std::ios_base& ios, type _type) {
    ios.imbue(GetLocale(_type));
}

std::locale Locale::GetLocale(std::ios_base& ios) {
    return ios.getloc();
}

std::string Locale::GetStringLocale(std::ios_base& ios) {
    return ios.getloc().name();
}

std::string Locale::GetStringLocale(type _type) {
    switch (_type)
    {
    case Locale::standart:
        return "C";
    case Locale::ru_win1251:
        return "Russian_Russia.1251";
    case Locale::en_win1251:
        return "English_United States.1251";
    case Locale::ru_utf8:
        return "ru_RU.UTF-8";
    case Locale::en_utf8:
        return "en_US.UTF-8";
    case Locale::win1251:
        return ".1251";
    case Locale::utf8:
        return ".UTF-8";
    }
    return "";
}