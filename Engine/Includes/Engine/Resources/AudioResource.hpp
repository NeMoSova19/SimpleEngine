#pragma once
#include <Engine/Resources/Resource.hpp>
#include <Miniaudio/miniaudio.h>
#include <iostream>

class AudioResource : public Resource {
public:
    ma_engine  engine;     
    ma_decoder decoder;   
    ma_uint8* audioData;  
    size_t audioDataSize;  
    ma_uint64 frameCount;  
    ma_device device;     
    ma_result result;      

    bool Load(const std::filesystem::path& path) override; 
    bool Save(const std::filesystem::path& path) override; 
    void Release() override;

    /*
    void PlayHighLevel();  // удалить
    void PlayLowLevel();   // удалить
    bool isLoaded = false; // удалить
    */

private:

    static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
};
