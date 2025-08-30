#include <Statistics/RAM_Info.hpp>
#include <Statistics/Proc_Info.hpp>
#include <Windows.h>
#include <iostream>
#include <pdh.h>
#pragma comment(lib, "pdh.lib")

RAM_Info::RAMbytes RAM_Info::TotalBytes()
{
    static MEMORYSTATUSEX status = { .dwLength = sizeof(MEMORYSTATUSEX) };

    if (GlobalMemoryStatusEx(&status))
    {
        return static_cast<RAMbytes>(status.ullTotalPhys);
    }

    return RAMbytes();
}

RAM_Info::RAMbytes RAM_Info::BytesFreeAll()
{
    static MEMORYSTATUSEX status = { .dwLength = sizeof(MEMORYSTATUSEX) };

    if (GlobalMemoryStatusEx(&status))
    {
        return static_cast<RAMbytes>(status.ullAvailPhys);
    }

    return RAMbytes();
}

RAM_Info::RAMbytes RAM_Info::BytesUsageAll()
{
    static MEMORYSTATUSEX status = { .dwLength = sizeof(MEMORYSTATUSEX) };

    if (GlobalMemoryStatusEx(&status))
    {
        return static_cast<RAMbytes>(status.ullTotalPhys) - static_cast<SIZE_T>(status.ullAvailPhys);
    }

    return RAMbytes();
}

RAM_Info::RAMbytes RAM_Info::BytesUsageByProc()
{
    PdhCollectQueryData(cpuQuery);
    PDH_FMT_COUNTERVALUE counterVal;

    if (PdhGetFormattedCounterValue(ram_proc_usage, PDH_FMT_LARGE, NULL, &counterVal) == ERROR_SUCCESS)
        return RAMbytes(counterVal.largeValue);

    return RAMbytes();
}

void PrintPdhError_RAM(DWORD errorCode)
{
    LPWSTR messageBuffer = nullptr;

    DWORD size = FormatMessageW(
        FORMAT_MESSAGE_ALLOCATE_BUFFER |
        FORMAT_MESSAGE_FROM_HMODULE |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        GetModuleHandleW(L"pdh.dll"),  // Обязательно! PDH коды не все в kernel32
        errorCode,
        0,
        (LPWSTR)&messageBuffer,
        0,
        NULL);

    if (size)
    {
        std::wcerr << L"PDH Error: " << messageBuffer;
        LocalFree(messageBuffer);
    }
    else
    {
        std::wcerr << L"Unknown error code: " << std::hex << errorCode << '\n';
    }
}

RAM_Info::_::_() 
{
    const auto& processName = Proc_Info::Name();

    PDH_STATUS status = PdhOpenQuery(NULL, NULL, &cpuQuery);
    if (status != ERROR_SUCCESS) {
        std::cerr << "PdhOpenQuery error: " << status << std::endl;
        throw std::exception("PdhOpenQuery error");
    }

    status = PdhAddEnglishCounterA(cpuQuery, std::format(R"(\Process({})\Working Set - Private)", processName).c_str(), NULL, &ram_proc_usage);
    if (status != ERROR_SUCCESS) {
        std::cerr << std::format(R"(\Process({})\Working Set - Private error: )", processName) << std::endl;
        PrintPdhError_RAM(status);
    }

    PdhCollectQueryData(cpuQuery);
}

RAM_Info::_::~_()
{
    PdhCloseQuery(cpuQuery);
}