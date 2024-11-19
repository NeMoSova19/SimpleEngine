#pragma once
#include <Engine/System/Component.hpp>
#include <Miniaudio/miniaudio.h>
#include <Engine/System/Logger.hpp>
#include <Engine/Components/SoundSource.hpp>

// Initialize audio engine
void SoundSource::Awake() {
    ma_result result;

    // Инициализация аудио-движка
    result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        Logger::LogErr("Failed to initialize MiniAudio engine.");
        return;
    }
    Logger::LogInfo("MiniAudio engine initialized successfully.");

    // Настройка устройства воспроизведения
    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format = ma_format_f32;
    deviceConfig.playback.channels = 2;
    deviceConfig.sampleRate = 48000;
    deviceConfig.dataCallback = data_callback;
    deviceConfig.pUserData = &engine;

    result = ma_device_init(NULL, &deviceConfig, &device);
    if (result != MA_SUCCESS) {
        Logger::LogErr("Failed to initialize playback device.");
        ma_engine_uninit(&engine);
        return;
    }
    Logger::LogInfo("Playback device initialized successfully.");
}

bool SoundSource::Load(const std::filesystem::path& path) {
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

// Load audio file for short sounds
//void SoundSource::Load(const std::string& path) {
//    filePath = path;
//
//    ma_result result = ma_sound_init_from_file(&engine, filePath.c_str(), MA_SOUND_FLAG_DECODE, NULL, NULL, &sound);
//    if (result != MA_SUCCESS) {
//        Logger::LogErr("Failed to load file: " + filePath);
//    }
//    else {
//        Logger::LogInfo("File loaded successfully: " + filePath);
//    }
//}

void SoundSource::Play() {
    if (state == Playing) {
        Logger::LogInfo("Sound is already playing.");
        return;
    }
    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
    deviceConfig.playback.format = decoder.outputFormat;
    deviceConfig.playback.channels = decoder.outputChannels;
    deviceConfig.sampleRate = decoder.outputSampleRate;
    deviceConfig.dataCallback = data_callback;
    deviceConfig.pUserData = &decoder;

    result = ma_device_init(NULL, &deviceConfig, &device);
    if (result == MA_SUCCESS) {
        state = Playing;
        ma_device_start(&device); // Запуск устройства вывода
        Logger::LogInfo("Playback started.");
    }
    else {
        Logger::LogErr("Failed to start playback.");
    }

}
// Start playback
//void SoundSource::Play() {
//
//
//    ma_result result = ma_sound_start(&sound);
//    if (result == MA_SUCCESS) {
//        state = Playing;
//        ma_device_start(&device); // Запуск устройства вывода
//        Logger::LogInfo("Playback started.");
//    }
//
//}

// Pause playback
void SoundSource::Pause() {
    if (state == Playing) {
        ma_sound_stop(&sound);
        state = Paused;
        Logger::LogInfo("Playback paused.");
    }
}

// Stop playback
void SoundSource::Stop() {
    ma_sound_stop(&sound);
    state = Stopped;
    Logger::LogInfo("Playback stopped.");
}

// Replay playback
void SoundSource::Replay() {
    Stop();
    Play();
}

// Set looping playback
void SoundSource::SetRepeat(bool loop) {
    ma_sound_set_looping(&sound, loop);
}

// Get current looping state
bool SoundSource::GetRepeat() const {
    return ma_sound_is_looping(&sound);
}

// Set current playback time
void SoundSource::SetCurrentTime(float seconds) {
    ma_sound_seek_to_pcm_frame(&sound, static_cast<ma_uint64>(seconds * ma_engine_get_sample_rate(&engine)));
}

// Get current playback time
float SoundSource::GetCurrentTime() {
    ma_uint64 cursorFrame;
    ma_sound_get_cursor_in_pcm_frames(&sound, &cursorFrame);
    return static_cast<float>(cursorFrame) / ma_engine_get_sample_rate(&engine);
}

// Get sound duration
float SoundSource::GetDuration() {
    ma_uint64 lengthInFrames;
    ma_sound_get_length_in_pcm_frames(&sound, &lengthInFrames);
    return static_cast<float>(lengthInFrames) / ma_engine_get_sample_rate(&engine);
}

// Set playback speed
void SoundSource::SetSpeed(float speed) {
    ma_sound_set_pitch(&sound, speed);
}

// Get current playback speed
float SoundSource::GetSpeed() const {
    return ma_sound_get_pitch(&sound);
}

// Set volume
void SoundSource::SetVolume(float volume) {
    ma_sound_set_volume(&sound, volume);
}

// Get current volume
float SoundSource::GetVolume() const {
    return ma_sound_get_volume(&sound);
}

// Set balance (stereo panning)
void SoundSource::SetBalance(float balance) {
    ma_sound_set_pan(&sound, balance);
}

// Get current balance
float SoundSource::GetBalance() const {
    return ma_sound_get_pan(&sound);
}

// Get current sound state
SoundSource::State SoundSource::GetState() {
    if (ma_sound_is_playing(&sound)) return Playing;
    if (state == Paused) return Paused;
    return Stopped;
}

// Cleanup and deinitialize on object destruction
void SoundSource::OnDestroy() {
    ma_sound_uninit(&sound);
    ma_device_uninit(&device); // Освобождение устройства
    ma_engine_uninit(&engine);
}

void SoundSource::data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
    ma_decoder* pDecoder = (ma_decoder*)pDevice->pUserData;
    if (pDecoder == NULL) return;

    ma_decoder_read_pcm_frames(pDecoder, pOutput, frameCount, NULL);
    (void)pInput;
}


void TestSoundSource() {
    SoundSource soundSource;

    // Initialize audio engine
    soundSource.Awake();

    // Test loading audio file
    std::string filePath = "Audio/music.mp3"; // Specify the correct path to the test file
    soundSource.Load(filePath);

    // Test playback
    soundSource.Play();
    std::cout << "Current state after Play(): " << (soundSource.GetState() == SoundSource::Playing ? "Playing" : "Not Playing") << std::endl;
    
    // Test pause
    soundSource.Pause();
    std::cout << "Current state after Pause(): " << (soundSource.GetState() == SoundSource::Paused ? "Paused" : "Not Paused") << std::endl;

    // Test resuming playback
    soundSource.Play();
    std::cout << "Current state after Play(): " << (soundSource.GetState() == SoundSource::Playing ? "Playing" : "Not Playing") << std::endl;

    // Test stop
    soundSource.Stop();
    std::cout << "Current state after Stop(): " << (soundSource.GetState() == SoundSource::Stopped ? "Stopped" : "Not Stopped") << std::endl;

    // Test replay
    soundSource.Replay();
    std::cout << "Current state after Replay(): " << (soundSource.GetState() == SoundSource::Playing ? "Playing" : "Not Playing") << std::endl;

    // Test repeat mode
    soundSource.SetRepeat(true);
    std::cout << "Repeat mode: " << (soundSource.GetRepeat() ? "Enabled" : "Disabled") << std::endl;

    // Test volume control
    soundSource.SetVolume(0.5f);
    std::cout << "Volume set to: " << soundSource.GetVolume() << std::endl;

    // Test balance control
    soundSource.SetBalance(-0.5f); // -1.0 for left, 1.0 for right
    std::cout << "Balance set to: " << soundSource.GetBalance() << std::endl;

    // Test current time and duration functions
    std::cout << "Audio duration: " << soundSource.GetDuration() << " seconds" << std::endl;
    soundSource.SetCurrentTime(1.0f); // Seek to 1 second
    std::cout << "Current playback time: " << soundSource.GetCurrentTime() << " seconds" << std::endl;

    // Test playback speed control
    soundSource.SetSpeed(1.5f); // Speed up playback
    std::cout << "Playback speed set to: " << soundSource.GetSpeed() << std::endl;

    // Cleanup
    soundSource.OnDestroy();
}

void InteractiveTest() {
    SoundSource soundSource;

    // Инициализация
    soundSource.Awake();
    std::string filePath;
    std::cout << "Введите путь к аудио файлу: ";
    std::cin >> filePath;
    soundSource.Load(filePath);

    bool exit = false;
    while (!exit) {
        std::cout << "\n1. Play\n2. Pause\n3. Stop\n4. Replay\n5. Set Volume\n6. Set Balance\n7. Exit\n";
        std::cout << "Введите номер действия: ";
        int action;
        std::cin >> action;

        switch (action) {
        case 1:
            soundSource.Play();
            std::cout << "Текущее состояние: " << (soundSource.GetState() == SoundSource::Playing ? "Playing" : "Not Playing") << std::endl;
            break;
        case 2:
            soundSource.Pause();
            std::cout << "Текущее состояние: " << (soundSource.GetState() == SoundSource::Paused ? "Paused" : "Not Paused") << std::endl;
            break;
        case 3:
            soundSource.Stop();
            std::cout << "Текущее состояние: " << (soundSource.GetState() == SoundSource::Stopped ? "Stopped" : "Not Stopped") << std::endl;
            break;
        case 4:
            soundSource.Replay();
            std::cout << "Текущее состояние после Replay: " << (soundSource.GetState() == SoundSource::Playing ? "Playing" : "Not Playing") << std::endl;
            break;
        case 5:
            float volume;
            std::cout << "Введите уровень громкости (0.0 - 1.0): ";
            std::cin >> volume;
            soundSource.SetVolume(volume);
            std::cout << "Громкость установлена на: " << soundSource.GetVolume() << std::endl;
            break;
        case 6:
            float balance;
            std::cout << "Введите баланс (-1.0 - 1.0): ";
            std::cin >> balance;
            soundSource.SetBalance(balance);
            std::cout << "Баланс установлен на: " << soundSource.GetBalance() << std::endl;
            break;
        case 7:
            exit = true;
            break;
        default:
            std::cout << "Неверный выбор, попробуйте снова." << std::endl;
            break;
        }
    }

    soundSource.OnDestroy();
}


//int WinMain(int argc, char* argv[]) {
//    std::cout << "Тестирование класса SoundSource\n";
//    TestSoundSource();
//    return 0;
//}




// Функция для проверки состояния
//void PrintState(MusicSource& music) {
//    switch (music.GetState()) {
//    case MusicSource::Playing: std::cout << "Состояние: Playing\n"; break;
//    case MusicSource::Paused: std::cout << "Состояние: Paused\n"; break;
//    case MusicSource::Stopped: std::cout << "Состояние: Stopped\n"; break;
//    }
//}
//
//// Основная функция тестирования
//int main() {
//    MusicSource music;
//
//    // Инициализация движка
//    music.Awake();
//
//    // Загрузка аудиофайла
//    music.Load("path/to/your/audio/file.mp3");
//
//    // Проверка текущего состояния
//    PrintState(music);
//
//    // Воспроизведение звука
//    music.Play();
//    std::cout << "Воспроизведение звука...\n";
//    PrintState(music);
//
//    // Установка громкости и баланса
//    music.SetVolume(0.5f);
//    music.SetBalance(0.0f);
//
//    // Получение текущего времени воспроизведения
//    std::cout << "Текущая позиция: " << music.GetCurrentTime() << " секунд\n";
//    std::cout << "Длительность трека: " << music.GetDuration() << " секунд\n";
//
//    // Ожидание нескольких секунд
//    std::this_thread::sleep_for(std::chrono::seconds(3));
//
//    // Приостановка воспроизведения
//    music.Pause();
//    std::cout << "Воспроизведение приостановлено...\n";
//    PrintState(music);
//
//    // Ожидание нескольких секунд
//    std::this_thread::sleep_for(std::chrono::seconds(2));
//
//    // Возобновление воспроизведения
//    music.Play();
//    std::cout << "Воспроизведение возобновлено...\n";
//    PrintState(music);
//
//    // Остановка воспроизведения
//    std::this_thread::sleep_for(std::chrono::seconds(2));
//    music.Stop();
//    std::cout << "Воспроизведение остановлено.\n";
//    PrintState(music);
//
//    // Освобождение ресурсов
//    music.OnDestroy();
//
//    return 0;
//}