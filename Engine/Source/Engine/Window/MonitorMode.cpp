#include <Engine/Window/MonitorMode.hpp>
#include <Engine/Window/VideoMode.hpp>
#include <Windows.h>
#include <stdexcept>
#include <iostream>

size_t MonitorMode::GetCount() {
	return GetAllAvailable().size();
}


MonitorMode MonitorMode::GetPrimary() {
	auto monitors = GetAllAvailable();
	for (const auto& monitor : monitors) {
		if (monitor.isPrimary)
			return monitor;
	}
	throw std::runtime_error("Основной монитор не найден.");
}


std::vector<MonitorMode> MonitorMode::GetAllAvailable() {
	std::vector<MonitorMode> monitors;

	// Структура для передачи данных в callback-функцию
	struct CallbackData {
		std::vector<MonitorMode>* monitors;
		size_t currentId;
	} data{ &monitors, 0 };

	// Callback для EnumDisplayMonitors
	auto MonitorEnumProc = [](HMONITOR hMonitor, HDC, LPRECT, LPARAM lParam) -> BOOL {
		CallbackData* pData = reinterpret_cast<CallbackData*>(lParam);
		MONITORINFOEX mi;
		mi.cbSize = sizeof(mi);
		if (GetMonitorInfo(hMonitor, reinterpret_cast<MONITORINFO*>(&mi))) {
			// Создаем объект MonitorMode с использованием приватного конструктора
			MonitorMode mod(
				pData->currentId,
				(intptr_t)hMonitor,
				mi.szDevice,
				(mi.dwFlags & MONITORINFOF_PRIMARY) != 0
			);
			pData->monitors->push_back(mod);
			pData->currentId++;
		}
		return TRUE;
		};

	if (!EnumDisplayMonitors(NULL, NULL, MonitorEnumProc, reinterpret_cast<LPARAM>(&data))) {
		throw std::runtime_error("Не удалось перечислить мониторы.");
	}
	return monitors;
}

bool MonitorMode::SetDisplayResolution(VideoMode videoMode, uint32_t refreshRate)
{
	DEVMODE devMode = {};
	devMode.dmSize = sizeof(DEVMODE);
	devMode.dmFields = DM_PELSWIDTH | DM_PELSHEIGHT | DM_BITSPERPEL | DM_DISPLAYFREQUENCY;

	devMode.dmPelsWidth = videoMode.width;
	devMode.dmPelsHeight = videoMode.height;
	devMode.dmBitsPerPel = videoMode.bitsPerPixel;
	devMode.dmDisplayFrequency = refreshRate;

	LONG result = ChangeDisplaySettingsEx(
		name.c_str(), // имя монитора (например, "\\\\.\\DISPLAY1")
		&devMode,
		NULL,
		CDS_FULLSCREEN, // или CDS_UPDATEREGISTRY | CDS_RESET для постоянного изменения
		NULL
	);

	if (result == DISP_CHANGE_SUCCESSFUL) {
		return true;
	}
	else {
		std::cerr << "Ошибка при смене разрешения: код " << result << std::endl;
		return false;
	}
}

void MonitorMode::ResetDisplayResolution()
{
	ChangeDisplaySettingsEx(name.c_str(), NULL, NULL, 0, NULL);
}

void MonitorMode::ResetDisplaysResolution()
{
	ChangeDisplaySettingsEx(NULL, NULL, NULL, 0, NULL);
}