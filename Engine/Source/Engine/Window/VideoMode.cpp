#include <Engine/Window/VideoMode.hpp>
#include <Windows.h>
#include <map>
#include <stdexcept>

VideoMode VideoMode::GetCurrent(MonitorMode const& monitor)
{
	DEVMODE dm = { 0 };
	dm.dmSize = sizeof(dm);
	if (!EnumDisplaySettings(monitor.name.c_str(), ENUM_CURRENT_SETTINGS, &dm)) {
		throw std::runtime_error("Не удалось получить текущие настройки дисплея для монитора " + std::to_string(monitor.id));
	}

	return VideoMode(dm.dmPelsWidth, dm.dmPelsHeight, { dm.dmDisplayFrequency }, dm.dmBitsPerPel);
}

// Пользовательский компаратор для сортировки от большего к меньшему
struct DescendingModeComparator {
	bool operator()(const std::tuple<int, int, int>& lhs, const std::tuple<int, int, int>& rhs) const {
		// Сравниваем сначала ширину, затем высоту, затем глубину цвета — всё по убыванию
		if (std::get<0>(lhs) != std::get<0>(rhs))
			return std::get<0>(lhs) > std::get<0>(rhs);
		if (std::get<1>(lhs) != std::get<1>(rhs))
			return std::get<1>(lhs) > std::get<1>(rhs);
		return std::get<2>(lhs) > std::get<2>(rhs);
	}
};

std::vector<VideoMode> VideoMode::GetAllAvailable(MonitorMode const& monitor)
{
	// Карта для группировки режимов по ключу (width, height, bitsPerPixel)
	std::map<std::tuple<int, int, int>, std::set<uint32_t>, DescendingModeComparator> modeMap;
	DEVMODE dm = { 0 };
	dm.dmSize = sizeof(dm);
	int modeIndex = 0;

	// Перебираем все режимы, поддерживаемые монитором
	while (EnumDisplaySettings(monitor.name.c_str(), modeIndex, &dm)) {
		auto key = std::make_tuple(dm.dmPelsWidth, dm.dmPelsHeight, dm.dmBitsPerPel);
		modeMap[key].insert(dm.dmDisplayFrequency);
		modeIndex++;
	}

	// Формируем итоговый вектор VideoMode
	std::vector<VideoMode> modes;
	for (const auto& [key, refreshRates] : modeMap) {
		int width, height, bitsPerPixel;
		std::tie(width, height, bitsPerPixel) = key;
		modes.emplace_back(width, height, refreshRates, bitsPerPixel);
	}
	return modes;
}