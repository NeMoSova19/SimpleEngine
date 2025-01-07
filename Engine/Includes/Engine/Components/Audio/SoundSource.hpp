#pragma once
#include <Engine/System/Component.hpp>
#include <Miniaudio/miniaudio.h>
#include <Engine/System/Logger.hpp>

// Налету, для коротких звуков
struct SoundSource : virtual Component {
public:
    enum State { Stopped, Playing };

    void Awake();
    void Unload();
    bool Load(const std::filesystem::path& path);
    void Play();
    void Pause();
    void Stop();
    void AddVolume(float add);
    void SetVolume(float volume);
    float GetVolume();
    State GetState() const;
    void OnDestroy();

    bool isInitialized{ false };
    std::string filePath;                   // Путь к текущему звуку
    ma_engine engine{};                     // Основной аудиодвижок
    State state{ State::Stopped };            // Состояние воспроизведения
};