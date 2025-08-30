#pragma once
#include <map>
#include <memory>
#include <string>

#ifndef STATISTICS_DLL

#ifdef STATISTICS_EXPORTS
#define STATISTICS_DLL __declspec(dllexport)

#else								 
#define STATISTICS_DLL __declspec(dllimport)
#endif

#endif

class IGPU
{
public:
	using IGPUmemory = size_t;
	using IGPUtemp = unsigned int;
	using IGPUpercent = unsigned int;
	using IGPUpower = unsigned int;

	enum VendorID : unsigned long long
	{
		AMD = 0x1002,
		NVIDIA = 0x10DE,
		Intel = 0x8086
	};

	virtual IGPUpercent GetCurrentUsed() = 0;
	virtual IGPUmemory GetCurrentMemoryUsed() = 0;
	virtual IGPUpower GetCurrentPower() = 0;
	virtual IGPUtemp GetCurrentTemperature() = 0;
};

class GPU_Info
{
public:
	using GPUname = std::string;
	using GPUtimer = size_t;
	using GPUmemory = size_t;

	STATISTICS_DLL static const std::map<GPUname, GPU_Info>& GetAllDevices();

	STATISTICS_DLL static const GPU_Info& GetCurrentDevice();

	STATISTICS_DLL const GPUname&	GetName() const;
	STATISTICS_DLL const GPUname&	GetVendor() const;
	STATISTICS_DLL const GPUname&	GetDriverVersion() const;
	STATISTICS_DLL GPUmemory		GetMemorySize() const;
	STATISTICS_DLL GPUtimer		GetProfilingTimerResolution() const;

	STATISTICS_DLL IGPU::IGPUpercent GetCurrentUsed() const;
	STATISTICS_DLL IGPU::IGPUmemory GetCurrentMemoryUsed() const;
	STATISTICS_DLL IGPU::IGPUpower GetCurrentPower() const;
	STATISTICS_DLL IGPU::IGPUtemp GetCurrentTemperature() const;

private:
	GPU_Info() = default;
	static std::map<GPUname, GPU_Info> _GetAllGPUInfo();

	GPUname m_name;
	GPUname m_vendor;
	GPUname m_driverVersion;
	GPUmemory m_memorySize;
	GPUtimer m_profilingTimerResolution;
	std::unique_ptr<IGPU> m_interface;
};