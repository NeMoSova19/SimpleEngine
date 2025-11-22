#pragma once
#include <string>
#include <vector>
#include <Engine/Settings.hpp>

struct VideoMode;

struct ENGINE_API MonitorMode {
    const size_t id;           // Уникальный идентификатор (порядковый номер)
    const intptr_t handle;
    const std::wstring name;    // Имя устройства монитора (например, "\\\\.\\DISPLAY1")
    const bool isPrimary;      // Является ли монитор основным

    MonitorMode() = delete;
    MonitorMode(size_t id, intptr_t handle, const std::wstring& name, bool isPrimary)
        : id(id), handle(handle), name(name), isPrimary(isPrimary)
    {
    }

    // Получение количества подключенных мониторов
    static size_t GetCount();

    // Получение основного монитора
    static MonitorMode GetPrimary();

    // Получение всех доступных мониторов
    static std::vector<MonitorMode> GetAllAvailable();

    bool SetDisplayResolution(VideoMode videoMode, uint32_t refreshRate);

    void ResetDisplayResolution();
    static void ResetDisplaysResolution();
};