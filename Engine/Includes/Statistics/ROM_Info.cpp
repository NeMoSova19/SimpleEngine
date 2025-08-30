#include <Statistics/ROM_Info.hpp>
#include <Statistics/Proc_Info.hpp>
#include <iostream>
#include <pdh.h>
#pragma comment(lib, "pdh.lib")


IO_Info::IObytes IO_Info::BytesRead()
{
    TryUpdate(0);
    PDH_FMT_COUNTERVALUE counterVal;

    if (PdhGetFormattedCounterValue(m_pdh_counters.io_read, PDH_FMT_LARGE, NULL, &counterVal) == ERROR_SUCCESS)
        return (IObytes)counterVal.largeValue;

    return 0;
}

IO_Info::IObytes IO_Info::BytesWritten()
{
    TryUpdate(1);
    PDH_FMT_COUNTERVALUE counterVal;

    if (PdhGetFormattedCounterValue(m_pdh_counters.io_write, PDH_FMT_LARGE, NULL, &counterVal) == ERROR_SUCCESS)
        return (IObytes)counterVal.largeValue;

    return 0;
}

void PrintPdhError_ROM(DWORD errorCode)
{
    LPWSTR messageBuffer = nullptr;

    DWORD size = FormatMessageW(
        FORMAT_MESSAGE_ALLOCATE_BUFFER |
        FORMAT_MESSAGE_FROM_HMODULE |
        FORMAT_MESSAGE_IGNORE_INSERTS,
        GetModuleHandleW(L"pdh.dll"),
        errorCode,
        0,
        (LPWSTR)&messageBuffer,
        0,
        NULL);

    if (size)
    {
        wprintf(L"PDH Error: %s\n", messageBuffer);
        LocalFree(messageBuffer);
    }
    else
    {
        wprintf(L"Unknown error code: 0x%08X\n", errorCode);
    }
}

void IO_Info::TryUpdate(size_t pos)
{
	if (needUpdateMask.test(pos))
	{
		auto ret = PdhCollectQueryData(cpuQuery);
		if (ret != ERROR_SUCCESS) PrintPdhError_ROM(ret);

		needUpdateMask.reset();
	}
	needUpdateMask.set(pos);
}

//
IO_Info::_::_()
{
    const auto& processName = Proc_Info::Name();

    PDH_STATUS status = PdhOpenQuery(NULL, NULL, &cpuQuery);
    if (status != ERROR_SUCCESS) {
        std::cerr << "PdhOpenQuery error: " << status << std::endl;
        throw std::exception("PdhOpenQuery error");
    }

    status = PdhAddEnglishCounterA(cpuQuery, std::format(R"(\Process({})\IO Write Bytes/sec)", processName).c_str(), NULL, &m_pdh_counters.io_write);
    if (status != ERROR_SUCCESS) {
        std::cerr << std::format(R"(\Process({})\IO Write Bytes/sec error: )", processName) << status << std::endl;
    }

    status = PdhAddEnglishCounterA(cpuQuery, std::format(R"(\Process({})\IO Read Bytes/sec)", processName).c_str(), NULL, &m_pdh_counters.io_read);
    if (status != ERROR_SUCCESS) {
        std::cerr << std::format(R"(\Process({})\IO Read Bytes/sec error:)", processName) << status << std::endl;
    }


    PdhCollectQueryData(cpuQuery);
}

IO_Info::_::~_()
{
    PdhCloseQuery(cpuQuery);
}