#include <Statistics/GPU_Info.hpp>
#include <Statistics/gpu/GPU_Nvidia.hpp>
#define CL_TARGET_OPENCL_VERSION 300
#include <Statistics/utils/cl.h>
#include <GL/glew.h>
#include <optional>
#include <vector>

#pragma comment(lib, "OpenCL.lib")
#pragma comment(lib, "opengl32.lib")

class GPU_Intel : public IGPU
{
    IGPUmemory GetCurrentMemoryUsed() override
    {
        return IGPUmemory();
    }
    IGPUtemp GetCurrentTemperature() override
    {
        return IGPUtemp();
    }
    IGPUpercent GetCurrentUsed() override
    {
        return IGPUmemory();
    }
    IGPUpower GetCurrentPower() override
    {
        return IGPUmemory();
    }
};

class GPU_AMD : public IGPU
{
    IGPUmemory GetCurrentMemoryUsed() override
    {
        return IGPUmemory();
    }
    IGPUtemp GetCurrentTemperature() override
    {
        return IGPUtemp();
    }
    IGPUpercent GetCurrentUsed() override
    {
        return IGPUmemory();
    }
    IGPUpower GetCurrentPower() override
    {
        return IGPUmemory();
    }
};

struct GPU_Info2 {
    // основное
    std::string name;
    std::string vendor;
    std::string driverVersion;

    // память
    cl_ulong globalMemSize;

    // таймер профилировщика
    cl_ulong profilingTimerResolution;
};

// Вспомогательная функция для запроса любого свойства устройства
template<typename T>
std::optional<T> getInfo(cl_device_id device, cl_device_info param) {
    T value{};
    cl_int err = clGetDeviceInfo(device, param, sizeof(T), &value, nullptr);
    if (err != CL_SUCCESS) return std::nullopt;
    return value;
}

// Специализация для строк
std::optional<std::string> getInfoString(cl_device_id device, cl_device_info param) {
    size_t size = 0;
    cl_int err = clGetDeviceInfo(device, param, 0, nullptr, &size);
    if (err != CL_SUCCESS || size == 0) return std::nullopt;

    std::vector<char> buf(size);
    err = clGetDeviceInfo(device, param, size, buf.data(), nullptr);
    if (err != CL_SUCCESS) return std::nullopt;

    // убираем завершающий '\0', если есть
    if (!buf.empty() && buf.back() == '\0')
        buf.pop_back();

    return std::string(buf.begin(), buf.end());
}

std::map<GPU_Info::GPUname, GPU_Info> GPU_Info::_GetAllGPUInfo() {
    std::map<GPU_Info::GPUname, GPU_Info> result;
    cl_uint numPlatforms = 0;

    if (clGetPlatformIDs(0, nullptr, &numPlatforms) != CL_SUCCESS || numPlatforms == 0)
        return {};

    std::vector<cl_platform_id> platforms(numPlatforms);
    clGetPlatformIDs(numPlatforms, platforms.data(), nullptr);

    for (auto platform : platforms) {
        cl_uint numDevices = 0;
        if (clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, 0, nullptr, &numDevices) != CL_SUCCESS || numDevices == 0)
            continue;

        std::vector<cl_device_id> devices(numDevices);
        clGetDeviceIDs(platform, CL_DEVICE_TYPE_GPU, numDevices, devices.data(), nullptr);

        for (auto dev : devices) {
            GPU_Info info;

            // строки
            info.m_name = getInfoString(dev, CL_DEVICE_NAME).value_or("N/A");
            auto key_name = info.m_vendor = getInfoString(dev, CL_DEVICE_VENDOR).value_or("N/A");
            info.m_driverVersion = getInfoString(dev, CL_DRIVER_VERSION).value_or("N/A");

            // основные числовые параметры
            info.m_memorySize = getInfo<cl_ulong>(dev, CL_DEVICE_GLOBAL_MEM_SIZE).value_or(0);
            auto vendor_id = getInfo<cl_ulong>(dev, CL_DEVICE_VENDOR_ID).value_or(0);

            info.m_profilingTimerResolution = getInfo<cl_ulong>(dev, CL_DEVICE_PROFILING_TIMER_RESOLUTION).value_or(0);

            switch ((IGPU::VendorID)vendor_id)
            {
            case IGPU::AMD:
                info.m_interface = std::make_unique<GPU_AMD>();
                break;
            case IGPU::NVIDIA:
                info.m_interface = std::make_unique<GPU_Nvidia>();
                break;
            case IGPU::Intel:
                info.m_interface = std::make_unique<GPU_Intel>();
                key_name = "Intel";
                break;
            }

            result.emplace(key_name, std::move(info));
        }
    }

    return result;
}

const std::map<GPU_Info::GPUname, GPU_Info>& GPU_Info::GetAllDevices()
{
    static std::map<GPUname, GPU_Info> gpu_instances{ std::move(_GetAllGPUInfo()) };
    return gpu_instances;
}
#include <Windows.h>
#include <iostream>

const GPU_Info& GPU_Info::GetCurrentDevice()
{
    //static const char* renderer = (const char*)glGetString(GL_RENDERER);
    static const char* vendor = (const char*)glGetString(GL_VENDOR);
    //static const char* version = (const char*)glGetString(GL_VERSION);

    return GetAllDevices().at(vendor);
}

const GPU_Info::GPUname& GPU_Info::GetName() const
{
    return m_name;
}

const GPU_Info::GPUname& GPU_Info::GetVendor() const
{
    return m_vendor;
}

const GPU_Info::GPUname& GPU_Info::GetDriverVersion() const
{
    return m_driverVersion;
}

GPU_Info::GPUmemory GPU_Info::GetMemorySize() const
{
    return m_memorySize;
}

GPU_Info::GPUtimer GPU_Info::GetProfilingTimerResolution() const
{
    return m_profilingTimerResolution;
}

IGPU::IGPUpercent GPU_Info::GetCurrentUsed() const
{
    return m_interface->GetCurrentUsed();
}

IGPU::IGPUmemory GPU_Info::GetCurrentMemoryUsed() const
{
    return m_interface->GetCurrentMemoryUsed();
}

IGPU::IGPUpower GPU_Info::GetCurrentPower() const
{
    return m_interface->GetCurrentPower();
}

IGPU::IGPUtemp GPU_Info::GetCurrentTemperature() const
{
    return m_interface->GetCurrentTemperature();
}