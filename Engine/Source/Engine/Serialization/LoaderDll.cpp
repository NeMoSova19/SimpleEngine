#include <Engine/Serialization/LoaderDll.hpp>
#include <Windows.h>
#include <iostream>

LoaderDll::LoaderDll(std::wstring path)
{
    if (!Load(path)) {
        std::cout << "Library not found\n";
    }
}

LoaderDll::~LoaderDll()
{
    UnLoad();
}

bool LoaderDll::Load(std::wstring path)
{
    ref = LoadLibraryW(path.c_str());
    if (ref) return true;
    return false;
}

void LoaderDll::UnLoad()
{
    if (ref) {
        FreeLibrary((HMODULE)ref);
        ref = nullptr;
    }
}

void* LoaderDll::GetFunc(std::string func)
{
    return GetProcAddress((HMODULE)ref, func.c_str());
}