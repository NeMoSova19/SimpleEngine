#pragma once
#include <Engine/Core/Component.hpp>
#include <Miniaudio/miniaudio.h>
#include <Engine/Debug/Logger.hpp>

struct AudioFile : FileObject {

    static std::shared_ptr<AudioFile> Create();

    const fs::path& GetPathToAudio() const;

private:
    AudioFile() = default;

    fs::path pathToAudio;

    void LoadFromFile() override;
    void SaveToFile() override;

    static void inspectorViewPtr(Type& var, std::string name, size_t id);

    CLASSREGISTER1(AudioFile)
        PATHFORCOMPONENT("Audio/")
    ADDBASES(AudioFile, FileObject)
        type->inspectorViewPtr = inspectorViewPtr;
    CLASSREGISTER2(AudioFile)
};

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

    void FilePathSetter(std::shared_ptr<AudioFile> f);
    void SetState(bool is_played);

    std::shared_ptr<AudioFile> filePath;    // Путь к текущему звуку
    bool isPlayed{ false };
    float volume{ 0.f };

    bool isInitialized{ false };
    ma_engine engine{};                     // Основной аудиодвижок
    State state{ State::Stopped };            // Состояние воспроизведения

    CLASSREGISTER1(SoundSource)
        PATHFORCOMPONENT("Audio/")
    ADDBASES(SoundSource, Component)
    DEFINEMETHOD(SoundSource, FilePathSetter)
    DEFINEMETHOD(SoundSource, SetVolume)
    DEFINEMETHOD(SoundSource, SetState)
    DEFINEVARSETTER(SoundSource, filePath, FilePathSetter)
    DEFINEVARSETTER(SoundSource, volume, SetVolume)
    DEFINEVARSETTER(SoundSource, isPlayed, SetState)
    CLASSREGISTER2(SoundSource)
};