#pragma once
#include <string>

/*
* Generate a Universal Unique Identifier using windows api.
*/
struct UID {
    // ≈сли не удалось создать UUID то вернет пустую строку
    static std::string Generate();
};