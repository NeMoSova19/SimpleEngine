#include <Engine/Localization/Converter.hpp>
#include <Statistics/Proc_Info.hpp>
#include <Statistics/CPU_Intel.hpp>
#include <Windows.h>
#include <iostream>

struct data_s {
    std::string m_name;
    std::string m_name_ext;
    std::string m_full_name_ext;
};

struct data_w {
    std::wstring m_name;
    std::wstring m_name_ext;
    std::wstring m_full_name_ext;
};

data_s _GetDataS() {
    char buffer[MAX_PATH];
    if (GetModuleFileNameA(NULL, buffer, MAX_PATH) == 0) {
        std::cerr << "Proc_Info: Get process name failed\n";
        throw std::exception("Proc_Info: Get process name failed");
    }

    char* exeName = strrchr(buffer, '\\');
    exeName = exeName ? exeName + 1 : buffer;

    char* dot = strrchr(exeName, '.');

    data_s data;
    data.m_full_name_ext = std::string(buffer);
    data.m_name_ext = std::string(exeName);
    data.m_name = std::string(exeName, dot);
    return data;
}

data_w _GetDataW() {
    wchar_t buffer[MAX_PATH];
    if (GetModuleFileNameW(NULL, buffer, MAX_PATH) == 0) {
        std::cerr << "Proc_Info: Get process name failed\n";
        throw std::exception("Proc_Info: Get process name failed");
    }

    wchar_t* exeName = wcsrchr(buffer, '\\');
    exeName = exeName ? exeName + 1 : buffer;

    wchar_t* dot = wcsrchr(exeName, '.');

    data_w data;
    data.m_full_name_ext = std::wstring(buffer);
    data.m_name_ext = std::wstring(exeName);
    data.m_name = std::wstring(exeName, dot);
    return data;
}

const data_s& GetDataS() {
    static data_s data = _GetDataS();
    return data;
}

const data_w& GetDataW() {
    static data_w data = _GetDataW();
    return data;
}

const std::string& Proc_Info::Name()
{
    return GetDataS().m_name;
}

const std::string& Proc_Info::NameWithExtension()
{
    return GetDataS().m_name_ext;
}

const std::string& Proc_Info::FullName()
{
    return GetDataS().m_full_name_ext;
}

static std::vector<std::string> GetArgs() {
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);

    std::vector<std::string> args(argc);

    for (int i = 0; i < argc; ++i)
    {
        //std::wstring arg = argv[i];
        args[i] = _to_ANSI(argv[i]);
    }

    LocalFree(argv);

    return args;
}

static std::vector<std::wstring> GetWArgs() {
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);

    std::vector<std::wstring> args(argc);

    for (int i = 0; i < argc; ++i) args[i] = argv[i];

    args.push_back(LR"(external\local-path\test.proj)");

    LocalFree(argv);

    return args;
}

const std::vector<std::string>& Proc_Info::Args()
{
    static auto args = GetArgs();
    return args;
}

const std::wstring& Proc_Info::WName()
{
    return GetDataW().m_name;
}

const std::wstring& Proc_Info::WNameWithExtension()
{
    return GetDataW().m_name_ext;
}

const std::wstring& Proc_Info::WFullName()
{
    return GetDataW().m_full_name_ext;
}

const std::vector<std::wstring>& Proc_Info::WArgs()
{
    static auto wargs = GetWArgs();
    return wargs;
}

const size_t& Proc_Info::PID()
{
    static size_t m_pid = GetCurrentProcessId();
    return m_pid;
}
