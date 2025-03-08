#pragma once
#include <string>
#include <unordered_map>

struct LoaderDll {
public:

    LoaderDll() = default;
    LoaderDll(std::wstring);
    LoaderDll(LoaderDll&&) = delete;
    ~LoaderDll();

    bool Load(std::wstring path);
    void UnLoad();

    void* GetFunc(std::string func);
    template<class T>
    T GetFunc(std::string func) {
        return static_cast<T>(GetFunc(func));
    }

private:
    void* ref{ nullptr };
};