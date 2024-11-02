#pragma once
#include "Resource.hpp"
#include <Engine/Audio/miniaudio.h>
#include <iostream>

class AudioResource : public Resource {
public:

    void Load(const std::filesystem::path& path) override;
    void Save(const std::filesystem::path& path) override;
    void Release() override;

    void PlayHighLevel();
    void PlayLowLevel();
    bool isLoaded = false;
private:
    ma_engine  engine;
    ma_decoder decoder;   
    ma_uint8* audioData;  
    size_t audioDataSize;  
    ma_uint64 frameCount;
    ma_device device;
    ma_result result;
    static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
};
