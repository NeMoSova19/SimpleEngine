#pragma once
#include <string>
#include <Engine/Settings.hpp>

/*
* Generate a Universal Unique Identifier using windows api.
*/
struct ENGINE_API UID {
    // ≈сли не удалось создать UUID то вернет пустую строку
    static std::string Generate();
};