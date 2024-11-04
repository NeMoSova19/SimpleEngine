#pragma once
#include <Engine/Resources/AudioResource.hpp>
#include <Miniaudio/miniaudio.h>
#include <Engine/System/Logger.hpp>


bool AudioResource::Load(const std::filesystem::path& path) {
    result = ma_decoder_init_file(path.string().c_str(), NULL, &decoder);
    if (result != MA_SUCCESS) {
        Logger::LogErrF("Loading audio file: {}", path.string());
        return false;
    }

    result = ma_decoder_get_length_in_pcm_frames(&decoder, &frameCount);
    if (result != MA_SUCCESS) {
        ma_decoder_uninit(&decoder);
        Logger::LogErrF("Getting audio length."); 
        return false;
    }

    audioDataSize = static_cast<size_t>(frameCount * ma_get_bytes_per_frame(decoder.outputFormat, decoder.outputChannels));
    audioData = new uint8_t[audioDataSize];

    //isLoaded = true;
    return true;
}

bool AudioResource::Save(const std::filesystem::path& path) {
    return false;
}

void AudioResource::Release() {
    //if (isLoaded) {
        delete[] audioData;
        audioData = nullptr;
        audioDataSize = 0;
        //isLoaded = false;
        ma_decoder_uninit(&decoder);
    //}
}

void AudioResource::data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    ma_decoder* pDecoder = (ma_decoder*)pDevice->pUserData;
    if (pDecoder == NULL) return;

    ma_decoder_read_pcm_frames(pDecoder, pOutput, frameCount, NULL);
    (void)pInput;
}

/*

void AudioResource::PlayHighLevel() {
    if (!isLoaded) {
        throw std::runtime_error("Аудиоданные не загружены.");
    }

    // Установка конфигурации инициализации устройства воспроизведения
    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format = decoder.outputFormat;
    deviceConfig.playback.channels = decoder.outputChannels;
    deviceConfig.sampleRate = decoder.outputSampleRate;
    deviceConfig.dataCallback = data_callback;
    deviceConfig.pUserData = &decoder;

    result = ma_device_init(NULL, &deviceConfig, &device);
    if (result != MA_SUCCESS) {
        throw std::runtime_error("Не удалось инициализировать устройство воспроизведения.");
    }

    result = ma_device_start(&device);
    if (result != MA_SUCCESS) {
        ma_device_uninit(&device);
        ma_decoder_uninit(&decoder);
        throw std::runtime_error("Не удалось запустить воспроизведение.");
    }

    std::cout << "Нажмите Enter для выхода...";
    getchar();

    ma_device_uninit(&device);
    ma_decoder_uninit(&decoder);
}

void AudioResource::PlayLowLevel() {
    if (!isLoaded) {
        throw std::runtime_error("Аудиоданные не загружены.");
    }

    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format = decoder.outputFormat;
    deviceConfig.playback.channels = decoder.outputChannels;
    deviceConfig.sampleRate = decoder.outputSampleRate;
    deviceConfig.dataCallback = data_callback;
    deviceConfig.pUserData = &decoder;

    ma_device device;
    ma_result result = ma_device_init(NULL, &deviceConfig, &device);
    if (result != MA_SUCCESS) {
        throw std::runtime_error("Не удалось инициализировать устройство воспроизведения.");
    }

    result = ma_device_start(&device);
    if (result != MA_SUCCESS) {
        ma_device_uninit(&device);
        throw std::runtime_error("Не удалось запустить воспроизведение.");
    }

    std::cout << "Нажмите Enter для выхода...";
    getchar();

    ma_device_uninit(&device);
    ma_decoder_uninit(&decoder);
}

//int main1() {
//
//    std::setlocale(0, "ru");
//
//
//    std::filesystem::path audioPath = "Engine\\Bin\\Audio\\music.mp3"; 
//
//    try {
//        auto audio = Resource::Create<AudioResource>(audioPath);
//
//        audio->PlayHighLevel();
//    }
//    catch (const std::runtime_error& e) {
//        std::cerr << "Ошибка: " << e.what() << "\n";
//        return -1;
//    }
//
//    return 0;
//}

*/