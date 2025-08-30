#include <Statistics/Proc_Info.hpp>
#include <Statistics/CPU_Intel.hpp>
#include <Windows.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <array>
#include <pdh.h>
#pragma comment(lib, "pdh.lib")
#include <Ols/OlsApi.h>
#pragma comment(lib, "WinRing0x64.lib")

using namespace std::chrono_literals;


enum {
    MSR_RAPL_POWER_UNIT = 0x606, // Единицы измерения мощности, энергии и времени.
    // Отсюда берутся коэффициенты для перевода "сырых" значений.

    MSR_PKG_ENERGY_STATUS = 0x611, // Накопленная энергия всего процессорного пакета (Package).
    // Снимать разницу между измерениями — вычислять среднюю мощность.

    MSR_PP0_ENERGY_STATUS = 0x639, // Накопленная энергия домена PP0 (ядра CPU).
    // Если процессор поддерживает раздельные домены.

    MSR_DRAM_ENERGY_STATUS = 0x619, // Накопленная энергия контроллера памяти (DRAM).
    // Актуально для серверных и некоторых мобильных CPU.

    MSR_PLATFORM_ENERGY_STATUS = 0x641, // Накопленная энергия всей платформы (Package + Uncore + DRAM).
    // Поддерживается не на всех CPU.

    IA32_PERF_CTL = 0x198,
    IA32_PERF_STATUS = 0x199,

    IA32_THERM_STATUS = 0x19C, // Показывает дельту до TjMax. 
    // Температура = TjMax - (eax >> 16 & 0x7F).

    IA32_TEMPERATURE_TARGET = 0x1A2,

    IA32_MPERF = 0xE7, // MPERF — счётчик активного времени ядра на максимальной частоте.
    // Используется вместе с APERF для расчёта эффективной частоты.

    IA32_APERF = 0xE8 // APERF — счётчик реального времени работы ядра.
    // (Эффективная частота = Базовая частота × APERF / MPERF).
};

typedef enum _SYSTEM_INFORMATION_CLASS {
    SystemProcessorPerformanceInformation = 8
    // ...
} SYSTEM_INFORMATION_CLASS;

typedef struct _SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION {
    LARGE_INTEGER IdleTime;       // Время простоя ядра
    LARGE_INTEGER KernelTime;     // Время ядра
    LARGE_INTEGER UserTime;       // Время пользовательского режима
    LARGE_INTEGER DpcTime;        // Время DPC
    LARGE_INTEGER InterruptTime;  // Время обработки прерываний
    ULONG InterruptCount;         // Количество прерываний
} SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION, * PSYSTEM_PROCESSOR_PERFORMANCE_INFORMATION;

// ------------> STATIC <------------
const CPU_Intel::CPUname& CPU_Intel::Name()
{
    return m_static_data.name;
}

const CPU_Intel::CPUname& CPU_Intel::Vendor()
{
    return m_static_data.vendor;
}

const CPU_Intel::CPUcount& CPU_Intel::NumberOfThreads()
{
    return m_static_data.logicalCoreCount;
}

const CPU_Intel::CPUcount& CPU_Intel::NumberOfCores()
{
    return m_static_data.physicalCoreCount;
}



// ---------> Special <--------
void PrintPdhError(DWORD errorCode);

int GetTJmax() {
    DWORD eax, edx;

    if (!Rdmsr(IA32_TEMPERATURE_TARGET, &eax, &edx))
        return 100;

    return (eax >> 16) & 0xFF;
}

void PrintPdhError(DWORD errorCode)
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
        wprintf(L"PDH Error: %s\n", messageBuffer);
        LocalFree(messageBuffer);
    }
    else
    {
        wprintf(L"Unknown error code: 0x%08X\n", errorCode);
    }
}

static NTSTATUS _NtQuerySystemInformation(ULONG SystemInformationClass, PVOID SystemInformation, ULONG SystemInformationLength, PULONG ReturnLength)
{
    using NtQuerySystemInformation_t = NTSTATUS(WINAPI*)(ULONG, PVOID, ULONG, PULONG);

    static NtQuerySystemInformation_t fn = 
        []() -> NtQuerySystemInformation_t 
        {
            HMODULE ntdll = GetModuleHandleW(L"ntdll.dll");
            if (!ntdll) return 0;

            return reinterpret_cast<NtQuerySystemInformation_t>(GetProcAddress(ntdll, "NtQuerySystemInformation"));
        }();

    if (!fn) return -1;
    return fn(SystemInformationClass, SystemInformation, SystemInformationLength, ReturnLength);
}

static double Li2Double(LARGE_INTEGER li) {
    return static_cast<double>(li.QuadPart);
}



// ---------> For Processor <--------
CPU_Intel::CPUtemp CPU_Intel::OverallTemperature()
{
    static auto tjMax = GetTJmax();
    CPUtemp temp = 0;
    DWORD eax, edx;

    int i = 0;
    HANDLE hThread = GetCurrentThread();
    CPUmask oldMask = SetThreadAffinityMask(hThread, NULL);
    for (auto& mask : m_static_data.physicalCoreMasks)
    {
        SetThreadAffinityMask(hThread, mask);

        if (Rdmsr(IA32_THERM_STATUS, &eax, &edx))
        {
            temp += tjMax - ((eax >> 16) & 0x7F);
        }
        i++;
    }

    SetThreadAffinityMask(hThread, oldMask);

    return temp / m_static_data.physicalCoreCount;
}

CPU_Intel::CPUfreq CPU_Intel::OverallFrequency()
{
    DWORD eax, edx;
    CPUfreq temp = 0;

    int i = 0;
    HANDLE hThread = GetCurrentThread();
    CPUmask oldMask = SetThreadAffinityMask(hThread, NULL);
    for (auto& mask : m_static_data.physicalCoreMasks)
    {
        SetThreadAffinityMask(hThread, mask);

        if (Rdmsr(IA32_PERF_CTL, &eax, &edx))
        {
            temp += CPUfreq(static_cast<double>((eax >> 8) & 0xFF) * 99.51);
        }

        i++;
    }

    SetThreadAffinityMask(hThread, oldMask);

    return temp / m_static_data.physicalCoreCount;
}

CPU_Intel::CPUload CPU_Intel::OverallLoad()
{
    //TryUpdate(0);
    PdhCollectQueryData(m_static_data.cpuQuery);
    static PDH_FMT_COUNTERVALUE counterVal;

    if (PdhGetFormattedCounterValue(m_pdh_counters.cpu_load, PDH_FMT_DOUBLE, NULL, &counterVal) == ERROR_SUCCESS)
        return (CPUload)counterVal.doubleValue;
    
    return 0;
}

CPU_Intel::CPUenergy CPU_Intel::PackageEnergy()
{
    DWORD eax = 0, edx = 0;
    double energyUnits = 0.000015;

    if (Rdmsr(MSR_RAPL_POWER_UNIT, &eax, &edx)) {
        int unitBits = (eax >> 8) & 0x1F;
        energyUnits = 1.0 / (1ULL << unitBits);
    }

    unsigned long long raw = 0;
    if (Rdmsr(MSR_PKG_ENERGY_STATUS, &eax, &edx)) {
        raw = (static_cast<unsigned long long>(edx) << 32) | eax;
    }

    auto currentTime = std::chrono::high_resolution_clock::now();
    static std::chrono::steady_clock::time_point prevTime;

    double current = static_cast<double>(raw) * energyUnits;
    static double prev = current;

    CPUenergy watts = CPUenergy((current - prev) / ((currentTime - prevTime).count() / 1'000'000'000.f ));

    prev = current;
    prevTime = currentTime;

    return watts;
}

CPU_Intel::CPUenergy CPU_Intel::IAcoresEnergy()
{
    DWORD eax = 0, edx = 0;
    double energyUnits = 0.000015;

    if (Rdmsr(MSR_RAPL_POWER_UNIT, &eax, &edx)) {
        int unitBits = (eax >> 8) & 0x1F;
        energyUnits = 1.0 / (1ULL << unitBits);
    }

    unsigned long long raw = 0;
    if (Rdmsr(MSR_PP0_ENERGY_STATUS, &eax, &edx)) {
        raw = (static_cast<unsigned long long>(edx) << 32) | eax;
    }
    
    auto currentTime = std::chrono::high_resolution_clock::now();
    static std::chrono::steady_clock::time_point prevTime;

    double current = static_cast<double>(raw) * energyUnits;
    static double prev = current;

    CPUenergy watts = CPUenergy((current - prev) / ((currentTime - prevTime).count() / 1'000'000'000.f));

    prev = current;
    prevTime = currentTime;

    return watts;
}



// -----------> For Core <-----------
const CPU_Intel::vector<CPU_Intel::CPUtemp>& CPU_Intel::CoreTemperature()
{
    static vector<CPUtemp> coreTemp(m_static_data.physicalCoreCount, 0);
    static auto tjMax = GetTJmax();
    DWORD eax, edx;

    int i = 0;
    HANDLE hThread = GetCurrentThread();
    CPUmask oldMask = SetThreadAffinityMask(hThread, NULL);
    for (auto& mask : m_static_data.physicalCoreMasks)
    {
        SetThreadAffinityMask(hThread, mask);

        if (Rdmsr(IA32_THERM_STATUS, &eax, &edx)) 
        {
            coreTemp[i] = tjMax - ((eax >> 16) & 0x7F);
        }
        i++;
    }

    SetThreadAffinityMask(hThread, oldMask);

    return coreTemp;
}

const CPU_Intel::vector<CPU_Intel::CPUfreq>& CPU_Intel::CoreFrequency()
{
    static vector<CPUfreq> coreFreq(m_static_data.physicalCoreCount, 0);
    DWORD eax, edx;

    int i = 0;
    HANDLE hThread = GetCurrentThread();
    CPUmask oldMask = SetThreadAffinityMask(hThread, NULL);
    for (auto& mask : m_static_data.physicalCoreMasks)
    {
        SetThreadAffinityMask(hThread, mask);

        if (Rdmsr(IA32_PERF_CTL, &eax, &edx))
        {
            coreFreq[i] = CPUfreq(static_cast<double>((eax >> 8) & 0xFF) * 99.51);
        }

        i++;
    }

    SetThreadAffinityMask(hThread, oldMask);

    return coreFreq;
}

const CPU_Intel::vector<CPU_Intel::CPUload>& CPU_Intel::CoreLoad()
{
    static vector<SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION> currInfo(m_static_data.logicalCoreCount);
    ULONG retLen = 0;
    NTSTATUS status = _NtQuerySystemInformation(
        SystemProcessorPerformanceInformation,
        currInfo.data(),
        static_cast<ULONG>(sizeof(SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION) * m_static_data.logicalCoreCount),
        &retLen
    );

    static vector<SYSTEM_PROCESSOR_PERFORMANCE_INFORMATION> prevInfo = currInfo;

    static vector<CPUload> usage(m_static_data.logicalCoreCount, CPUload());

    for (ULONG i = 0; i < m_static_data.logicalCoreCount; ++i) {
        const double prevIdle = (double)prevInfo[i].IdleTime.QuadPart;
        const double currIdle = (double)currInfo[i].IdleTime.QuadPart;
        const double prevKernel = (double)prevInfo[i].KernelTime.QuadPart;
        const double currKernel = (double)currInfo[i].KernelTime.QuadPart;
        const double prevUser = (double)prevInfo[i].UserTime.QuadPart;

        const double currUser = (double)currInfo[i].UserTime.QuadPart;
        const double prevDpc = (double)prevInfo[i].DpcTime.QuadPart;
        const double currDpc = (double)currInfo[i].DpcTime.QuadPart;
        const double prevInt = (double)prevInfo[i].InterruptTime.QuadPart;
        const double currInt = (double)currInfo[i].InterruptTime.QuadPart;

        const double prevTotal = prevKernel + prevUser + prevDpc + prevInt;
        const double currTotal = currKernel + currUser + currDpc + currInt;

        const double deltaTotal = currTotal - prevTotal;
        const double deltaIdle = currIdle - prevIdle;

        usage[i] = 0;
        if (deltaTotal > 0) {
            usage[i] = CPUload((1.0 - deltaIdle / deltaTotal) * 100.0);
        }
    }

    prevInfo = currInfo;

    return usage;
}



//
static void GetName(CPU_Intel::CPUname& out_name) {
    std::array<int, 4> regs;
    char name[49] = {};
    for (int i = 0; i < 3; ++i) {
        __cpuid(reinterpret_cast<int*>(regs.data()), 0x80000002 + i);
        memcpy(name + i * 16, regs.data(), 16);
    }
    out_name = name;
}
static void GetVendor(CPU_Intel::CPUname& out_vendor) {
    std::array<int, 4> regs{};
    __cpuid(reinterpret_cast<int*>(regs.data()), 0);
    char vendor[13] = {};
    memcpy(vendor, &regs[1], 4);
    memcpy(vendor + 4, &regs[3], 4);
    memcpy(vendor + 8, &regs[2], 4);
    out_vendor = vendor;
}
static void UpdateProcessorCoresInfo(CPU_Intel::CPUcount& out_logicalCoreCount, CPU_Intel::CPUcount& out_physicalCoreCount, CPU_Intel::CPUmaskArray& out_physicalCoreMasks)
{
    DWORD len = 0;
    GetLogicalProcessorInformation(NULL, &len);
    if (GetLastError() != ERROR_INSUFFICIENT_BUFFER) {
        return;
    }

    std::vector<SYSTEM_LOGICAL_PROCESSOR_INFORMATION> buffer(len / sizeof(SYSTEM_LOGICAL_PROCESSOR_INFORMATION));
    if (!GetLogicalProcessorInformation(buffer.data(), &len)) {
        return;
    }

    out_logicalCoreCount = 0;
    out_physicalCoreCount = 0;
    out_physicalCoreMasks = {};

    for (const auto& info : buffer) {
        if (info.Relationship != RelationProcessorCore) continue;

        out_physicalCoreCount++;
        out_physicalCoreMasks.push_back(info.ProcessorMask);

        CPU_Intel::CPUmask mask = info.ProcessorMask;
        while (mask) {
            out_logicalCoreCount += (mask & 1);
            mask >>= 1;
        }
    }
}


//
CPU_Intel::_::_()
{
    if (!InitializeOls()) {
        std::cerr << "OLS is not initialized. Restart the program as administrator.\n";
        //throw std::runtime_error("WinRing0 initialization failed. Run as administrator.");
    }
    GetName(m_static_data.name);
    GetVendor(m_static_data.vendor);
    UpdateProcessorCoresInfo(m_static_data.logicalCoreCount, m_static_data.physicalCoreCount, m_static_data.physicalCoreMasks);

    const auto& processName = Proc_Info::Name();

    PDH_STATUS status = PdhOpenQuery(NULL, NULL, &m_static_data.cpuQuery);
    if (status != ERROR_SUCCESS) {
        std::cerr << "PdhOpenQuery error: " << status << std::endl;
        throw std::exception("PdhOpenQuery error");
    }

    status = PdhAddEnglishCounterW(m_static_data.cpuQuery, LR"(\Processor Information(_Total)\% Processor Utility)", NULL, &m_pdh_counters.cpu_load);
    if (status != ERROR_SUCCESS) {
        std::cerr << "PdhAddEnglishCounterW (CPU Load utility) error: " << status << std::endl;
    }

    PdhCollectQueryData(m_static_data.cpuQuery);
}

CPU_Intel::_::~_()
{
    PdhCloseQuery(m_static_data.cpuQuery);
    DeinitializeOls();
}