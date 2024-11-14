//#pragma once
//#include <Engine/System/Component.hpp>
//#include <Miniaudio/miniaudio.h>
//#include <Engine/System/Logger.hpp>
//#include <Engine/Components/MusicSource.hpp>
//
//
//void MusicSource::data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount) {
//    if (pDevice == nullptr || pDevice->pUserData == nullptr) {
//        Logger::LogErr("Ошибка: Указатель на устройство или пользовательские данные null в data_callback.");
//        return;
//    }
//
//    ma_decoder* pDecoder = (ma_decoder*)pDevice->pUserData;
//
//    // Проверка на null указатель для декодера
//    if (pDecoder == nullptr) {
//        Logger::LogErr("Ошибка: Указатель на декодер равен null в data_callback.");
//        return;
//    }
//
//    // Проверка, что у нас есть фреймы для чтения
//    if (frameCount == 0 || pOutput == nullptr) {
//        Logger::LogErr("Ошибка: Нулевой размер фреймов или выходной буфер null.");
//        return;
//    }
//
//    // Логирование для отслеживания количества фреймов и состояния
//    Logger::LogInfo("Чтение " + std::to_string(frameCount) + " PCM фреймов...");
//
//    // Чтение PCM-кадров из декодера в выходной буфер
//    ma_result result = ma_decoder_read_pcm_frames(pDecoder, pOutput, frameCount, NULL);
//    if (result != MA_SUCCESS) {
//        Logger::LogErr("Ошибка чтения PCM кадров из декодера. Код ошибки: " + std::to_string(result));
//        return;
//    }
//
//    // Преобразуем входной указатель в пустое значение, так как он не используется
//    (void)pInput;
//}
//
//void MusicSource::Awake() {
//    ma_result result = ma_engine_init(NULL, &engine);
//    if (result != MA_SUCCESS) {
//        Logger::LogErr("Ошибка инициализации MiniAudio");
//        return;
//    }
//    Logger::LogInfo("MiniAudio успешно инициализирован");
//
//    // Инициализация устройства воспроизведения
//    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
//    /*deviceConfig.playback.format = ma_format_f32;*/
//    deviceConfig.playback.channels = 2;
//    deviceConfig.sampleRate = 44100;
//    deviceConfig.dataCallback = MusicSource::data_callback;  // Указываем нашу функцию-коллбэк
//
//    // Инициализация устройства воспроизведения
//    result = ma_device_init(NULL, &deviceConfig, &device);
//    if (result != MA_SUCCESS) {
//        Logger::LogErr("Не удалось инициализировать устройство.");
//    }
//    else {
//        Logger::LogInfo("Устройство успешно инициализировано.");
//    }
//}
//
//void MusicSource::Load(std::shared_ptr<AudioResource> resource) {
//    // Проверяем, что переданный ресурс и данные в нем корректны
//    if (!resource) {
//        Logger::LogErr("Ошибка загрузки: ресурс равен nullptr.");
//        return;
//    }
//
//    if (!resource->audioData || resource->audioDataSize == 0) {
//        Logger::LogErr("Ошибка загрузки: аудио данные пусты или размер данных равен 0.");
//        return;
//    }
//
//    // Сохраняем переданный ресурс
//    this->resource = resource;
//
//    // Проверяем, что декодер был корректно инициализирован в AudioResource
//    if (resource->decoder.outputChannels == 0 || resource->decoder.outputSampleRate == 0) {
//        Logger::LogErr("Ошибка: декодер не был корректно инициализирован.");
//        return;
//    }
//
//    this->decoder = resource->decoder;
//}
//
//void MusicSource::Play() {
//    if (state == Playing) {
//        Logger::LogInfo("Sound is already playing.");
//        return;
//    }
//
//    if (!resource || !resource->audioData) {
//        Logger::LogErr("Ошибка: аудио ресурс не загружен или данные аудио пусты.");
//        return;
//    }
//
//    // Проверка состояния декодера
//    if (resource->decoder.outputChannels == 0 || resource->decoder.outputSampleRate == 0) {
//        Logger::LogErr("Ошибка: декодер не был корректно инициализирован.");
//        return;
//    }
//
//    Logger::LogInfo("Инициализация устройства для воспроизведения...");
//
//    ma_device_config deviceConfig = ma_device_config_init(ma_device_type_playback);
//    deviceConfig.playback.format = resource->decoder.outputFormat;
//    deviceConfig.playback.channels = resource->decoder.outputChannels;
//    deviceConfig.sampleRate = resource->decoder.outputSampleRate;
//    deviceConfig.dataCallback = MusicSource::data_callback;
//    deviceConfig.pUserData = &resource->decoder;
//
//    ma_result result = ma_device_init(NULL, &deviceConfig, &device);
//    if (result != MA_SUCCESS) {
//        Logger::LogErr("Ошибка при инициализации устройства для воспроизведения. Код ошибки: " + std::to_string(result));
//        return;
//    }
//
//    Logger::LogInfo("Устройство успешно инициализировано.");
//
//    result = ma_device_start(&device);
//    if (result != MA_SUCCESS) {
//        Logger::LogErr("Ошибка при запуске устройства воспроизведения. Код ошибки: " + std::to_string(result));
//        return;
//    }
//
//    Logger::LogInfo("Playback started.");
//    state = Playing;
//}
//
//
//void MusicSource::Pause() {
//    if (ma_sound_is_playing(&sound)) {
//        ma_sound_stop(&sound);
//        state = Paused;
//    }
//}
//
//void MusicSource::Stop() {
//    ma_sound_stop(&sound);
//    state = Stopped;
//}
//
//void MusicSource::Replay() {
//    Stop();
//    Play();
//}
//
//void MusicSource::SetRepeat(bool loop) {
//    if (resource) {
//        ma_sound_set_looping(&sound, loop);
//    }
//}
//
//bool MusicSource::GetRepeat() const {
//    return ma_sound_is_looping(&sound);
//}
//
//void MusicSource::SetCurrentTime(float seconds) {
//    ma_sound_seek_to_pcm_frame(&sound, static_cast<ma_uint64>(seconds * resource->decoder.outputSampleRate));
//}
//
//float MusicSource::GetCurrentTime() {
//    ma_uint64 cursorFrame;
//    ma_sound_get_cursor_in_pcm_frames(&sound, &cursorFrame);
//    float currentTime = static_cast<float>(cursorFrame) / ma_engine_get_sample_rate(&engine);
//    return currentTime;
//}
//
//float MusicSource::GetDuration() const {
//    return static_cast<float>(resource->frameCount) / resource->decoder.outputSampleRate;
//}
//
//void MusicSource::SetSpeed(float speed) {
//    ma_sound_set_pitch(&sound, speed);
//}
//
//float MusicSource::GetSpeed() const {
//    return ma_sound_get_pitch(&sound);  // Получаем значение pitch напрямую
//}
//
//void MusicSource::SetVolume(float volume) {
//    ma_sound_set_volume(&sound, volume);
//}
//
//float MusicSource::GetVolume() const {
//    return ma_sound_get_volume(&sound);
//}
//
//void MusicSource::SetBalance(float balance) {
//    ma_sound_set_pan(&sound, balance);
//}
//
//float MusicSource::GetBalance() const {
//    return ma_sound_get_pan(&sound);
//}
//
//MusicSource::State MusicSource::GetState() {
//    if (ma_sound_is_playing(&sound)) return Playing;
//    if (state == Paused) return Paused;
//    return Stopped;
//}
//
//void MusicSource::OnDestroy() {
//    // Завершаем и освобождаем ресурсы
//    ma_device_uninit(&device);
//    ma_engine_uninit(&engine);
//    if (resource) {
//        resource->Release();
//    }
//}
//
//
//// Функция для проверки состояния
//void PrintState(MusicSource& music) {
//    switch (music.GetState()) {
//    case MusicSource::Playing: std::cout << "Состояние: Playing\n"; break;
//    case MusicSource::Paused: std::cout << "Состояние: Paused\n"; break;
//    case MusicSource::Stopped: std::cout << "Состояние: Stopped\n"; break;
//    }
//}
//
//void TestMusicSource() {
//    MusicSource musicSource;
//
//    // Инициализация аудио движка
//    musicSource.Awake();
//
//    // Тест загрузки аудио файла
//    std::string filePath = "Engine/Bin/Audio/music.mp3";  // Укажите корректный путь к файлу
//    auto audioResource = Resource::Create<AudioResource>(filePath);
//    musicSource.Load(audioResource);
//
//    // Тест воспроизведения
//    musicSource.Play();
//    std::cout << "Current state after Play(): " << (musicSource.GetState() == MusicSource::Playing ? "Playing" : "Not Playing") << std::endl;
//    //while (1);
//    //// Пауза воспроизведения
//    //musicSource.Pause();
//    //std::cout << "Current state after Pause(): " << (musicSource.GetState() == MusicSource::Paused ? "Paused" : "Not Paused") << std::endl;
//
//    //// Возобновление воспроизведения
//    //musicSource.Play();
//    //std::cout << "Current state after Play(): " << (musicSource.GetState() == MusicSource::Playing ? "Playing" : "Not Playing") << std::endl;
//
//    //// Остановка воспроизведения
//    //musicSource.Stop();
//    //std::cout << "Current state after Stop(): " << (musicSource.GetState() == MusicSource::Stopped ? "Stopped" : "Not Stopped") << std::endl;
//
//    //// Тест повторного воспроизведения
//    //musicSource.Replay();
//    //std::cout << "Current state after Replay(): " << (musicSource.GetState() == MusicSource::Playing ? "Playing" : "Not Playing") << std::endl;
//
//    //// Тест режима повтора
//    //musicSource.SetRepeat(true);
//    //std::cout << "Repeat mode: " << (musicSource.GetRepeat() ? "Enabled" : "Disabled") << std::endl;
//
//    //// Управление громкостью
//    //musicSource.SetVolume(0.5f);
//    //std::cout << "Volume set to: " << musicSource.GetVolume() << std::endl;
//
//    //// Управление балансом
//    //musicSource.SetBalance(-0.5f); // -1.0 для левого, 1.0 для правого
//    //std::cout << "Balance set to: " << musicSource.GetBalance() << std::endl;
//
//    //// Получение длительности и управление текущим временем воспроизведения
//    //std::cout << "Audio duration: " << musicSource.GetDuration() << " seconds" << std::endl;
//    //musicSource.SetCurrentTime(1.0f); // Перемотка на 1 секунду
//    //std::cout << "Current playback time: " << musicSource.GetCurrentTime() << " seconds" << std::endl;
//
//    //// Управление скоростью воспроизведения
//    //musicSource.SetSpeed(1.5f); // Ускорение воспроизведения
//    //std::cout << "Playback speed set to: " << musicSource.GetSpeed() << std::endl;
//
//    //// Очистка ресурсов
//    //musicSource.OnDestroy();
//}
//
////int WinMain() {
////
////    // Создаем MusicSource
////    MusicSource musicSource;
////
////    // Инициализация
////
////    // Загружаем аудио ресурс
////    auto audioResource = Resource::Create<AudioResource>("Audio/music.mp3");
////
////
////    musicSource.Awake();
////
////    if (audioResource) {
////        // Загружаем в MusicSource
////        musicSource.Load(audioResource);
////
////        // Воспроизведение
////        musicSource.Play();
////
////        // Тестируем другие функции
////        musicSource.SetVolume(0.5f);
////        std::cout << "Текущая громкость: " << musicSource.GetVolume() << std::endl;
////
////        // Тест на получение продолжительности
////        std::cout << "Длительность: " << musicSource.GetDuration() << " сек." << std::endl;
////    }
////    else {
////        std::cerr << "Ошибка загрузки аудио ресурса!" << std::endl;
////    }
////
////    return 0;
////}