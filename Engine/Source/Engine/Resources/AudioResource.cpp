#include <Engine/Resources/AudioResource.hpp>
#include <Miniaudio/miniaudio.h>
#include <Engine/System/Logger.hpp>

bool AudioResource::Load(const std::filesystem::path& path) {
    filePath = path.string();

    // Инициализация декодера
    ma_result result = ma_decoder_init_file(filePath.c_str(), NULL, &decoder);
    if (result != MA_SUCCESS) {
        Logger::LogErrF("Ошибка загрузки аудио файла: {}", filePath);
        return false;
    }

    // Получаем количество PCM кадров
    result = ma_decoder_get_length_in_pcm_frames(&decoder, &frameCount);
    if (result != MA_SUCCESS) {
        ma_decoder_uninit(&decoder);
        Logger::LogErrF("Ошибка получения длины аудио для файла: {}", filePath);
        return false;
    }

    // Выделяем память под аудио данные
    audioDataSize = static_cast<size_t>(frameCount * ma_get_bytes_per_frame(decoder.outputFormat, decoder.outputChannels));
    audioData = new uint8_t[audioDataSize];
    Logger::LogInfo("Аудио ресурс успешно загружен: " + filePath);

    return true;
}

const std::string& AudioResource::GetPath() const {
    return filePath;
}

bool AudioResource::Save(const std::filesystem::path& path) {
    return false; // Не реализовано
}

void AudioResource::Release() {
    if (audioData) {
        delete[] audioData;
        audioData = nullptr;
    }
    audioDataSize = 0;
    ma_decoder_uninit(&decoder);
    Logger::LogInfo("Аудио ресурс освобожден: " + filePath);
}