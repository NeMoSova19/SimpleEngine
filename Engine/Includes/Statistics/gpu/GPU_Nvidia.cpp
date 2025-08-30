#include <Statistics/gpu/GPU_Nvidia.hpp>
#include <iostream>
#pragma comment(lib, "nvml.lib")

GPU_Nvidia::GPU_Nvidia()
{
    nvmlReturn_t result = nvmlInit();
    if (result != NVML_SUCCESS) {
        std::cerr << "Ошибка инициализации NVML: " << nvmlErrorString(result) << "\n";
        throw std::exception("Ошибка инициализации NVML");
    }

    unsigned int deviceCount = 0;
    result = nvmlDeviceGetCount(&deviceCount);
    if (result != NVML_SUCCESS) {
        std::cerr << "Не удалось получить количество устройств: " << nvmlErrorString(result) << "\n";
        nvmlShutdown();
        throw std::exception("Не удалось получить количество устройств");
    }

    if (deviceCount == 0) {
        std::cerr << "Не обнаружено ни одного устройства Nvidia\n";
        nvmlShutdown();
        throw std::exception("Не обнаружено ни одного устройства Nvidia");
    }

    result = nvmlDeviceGetHandleByIndex(0, &device);
    if (result != NVML_SUCCESS) {
        std::cerr << "Ошибка получения устройства #0: " << nvmlErrorString(result) << "\n";
        nvmlShutdown();
        throw std::exception("Ошибка получения устройства Nvidia");
    }
}

GPU_Nvidia::~GPU_Nvidia()
{
    nvmlShutdown();
}

GPU_Nvidia::IGPUmemory GPU_Nvidia::GetCurrentMemoryUsed()
{
    nvmlMemory_t mem;
    nvmlReturn_t result = nvmlDeviceGetMemoryInfo(device, &mem);
    if (result != NVML_SUCCESS) {
        std::cerr << "Ошибка получения использованной памяти GPU #0: " << nvmlErrorString(result) << "\n";
    }
    return mem.used / 1024 / 1024;
}

GPU_Nvidia::IGPUtemp GPU_Nvidia::GetCurrentTemperature()
{
    unsigned int temp = 0;
    nvmlReturn_t result = nvmlDeviceGetTemperature(device, NVML_TEMPERATURE_GPU, &temp);
    if (result != NVML_SUCCESS) {
        std::cerr << "Ошибка получения температуры GPU #0: " << nvmlErrorString(result) << "\n";
    }
    return temp;
}

GPU_Nvidia::IGPUpercent GPU_Nvidia::GetCurrentUsed()
{
    nvmlUtilization_t util;
    nvmlReturn_t result = nvmlDeviceGetUtilizationRates(device, &util);
    if (result != NVML_SUCCESS) {
        std::cerr << "Ошибка получения загруженности GPU #0: " << nvmlErrorString(result) << "\n";
    }
    return util.gpu;
}

GPU_Nvidia::IGPUpower GPU_Nvidia::GetCurrentPower()
{
    unsigned int power = 0;
    nvmlReturn_t result = nvmlDeviceGetPowerUsage(device, &power);
    if (result != NVML_SUCCESS) {
        std::cerr << "Ошибка получения мощности GPU #0: " << nvmlErrorString(result) << "\n";
    }
    return power / 1000;
}