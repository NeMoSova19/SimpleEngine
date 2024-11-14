#pragma once
#include <Engine/Resources/Resource.hpp>
#include <Miniaudio/miniaudio.h>
#include <iostream>

class AudioResource : public Resource {
public:
    ma_decoder decoder;          // Декодер для аудио ресурса
    ma_uint8* audioData = nullptr;  // Указатель на аудио данные
    size_t audioDataSize = 0;       // Размер аудио данных
    ma_uint64 frameCount = 0;       // Количество кадров
    std::string filePath;

    bool Load(const std::filesystem::path& path) override;
    bool Save(const std::filesystem::path& path) override;
    void Release() override;
    const std::string& GetPath() const;
};