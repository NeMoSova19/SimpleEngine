#pragma once
#include "Resource.hpp" // полный путь от Engine
#include <Engine/Audio/miniaudio.h> // перенести в другую папку
// #include <iostream>

class AudioResource : public Resource {
public:

    void Load(const std::filesystem::path& path) override; // изменить возвращаемый тип
    void Save(const std::filesystem::path& path) override; // изменить возвращаемый тип
    void Release() override;

    void PlayHighLevel();  // удалить
    void PlayLowLevel();   // удалить
    bool isLoaded = false; // удалить

private:
    ma_engine  engine;     // 
    ma_decoder decoder;    // 
    ma_uint8* audioData;   // 
    size_t audioDataSize;  // хранимые ресурсы должны быть public
    ma_uint64 frameCount;  // 
    ma_device device;      // 
    ma_result result;      // 
    static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
};
