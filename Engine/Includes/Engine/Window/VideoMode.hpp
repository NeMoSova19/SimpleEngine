#pragma once
#include <set>
#include <vector>
#include <Engine/Window/MonitorMode.hpp>
#include <Engine/Settings.hpp>

struct ENGINE_API VideoMode {
    VideoMode() = delete;
    VideoMode(int width, int height, std::set<uint32_t> refreshRate, int bitsPerPixel)
        : width(width), height(height), refreshRate(refreshRate), bitsPerPixel(bitsPerPixel)
    {
    }

    const int width;                    // Ширина в пикселях
    const int height;                   // Высота в пикселях
    const int bitsPerPixel;             // Глубина цвета
    const std::set<uint32_t> refreshRate;    // Частота обновления в Гц

    // Получение текущего режима (текущей конфигурации) указанного монитора
    static VideoMode GetCurrent(MonitorMode const& monitor = MonitorMode::GetPrimary());

    // Получение всех поддерживаемых режимов указанного монитора
    static std::vector<VideoMode> GetAllAvailable(MonitorMode const& monitor = MonitorMode::GetPrimary());
};