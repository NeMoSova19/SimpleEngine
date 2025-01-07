#pragma once
#include <Engine/System/Component.hpp>
#include <Miniaudio/miniaudio.h>
#include <Engine/System/Logger.hpp>
#include <Engine/Components/Audio/SoundSource.hpp>

// Initialize audio engine
void SoundSource::Awake() {
    ma_result result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        Logger::LogErr("Failed to initialize MiniAudio engine.");
        return;
    }
    Logger::LogInfo("MiniAudio engine initialized successfully.");
}

void SoundSource::Unload()
{
    // Останавливаем воспроизведение всех звуков
    ma_engine_set_volume(&engine, 0);
    ma_engine_stop(&engine);

    // Удаляем все звуки из движка
    ma_engine_uninit(&engine);

    // Реинициализация движка для возможности последующей работы
    ma_result result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        Logger::LogErr("Failed to reinitialize MiniAudio engine after unloading sounds.");
        return;
    }
    ma_engine_set_volume(&engine, 0.1f);

    // Сбрасываем состояние
    state = State::Stopped;

    Logger::LogInfo("All sounds have been unloaded and the engine has been reset.");
}

bool SoundSource::Load(const std::filesystem::path& path) {
    filePath = path.string();
    ma_result result = ma_engine_play_sound(&engine, path.string().c_str(), NULL);
    if (result != MA_SUCCESS) {
        Logger::LogErr("Failed to play sound");
        return false;
    }
    ma_engine_start(&engine);
    state = State::Playing;

    return true;
}

// ok
void SoundSource::Play() {
    if (state != State::Playing) {
        ma_engine_start(&engine);
        state = Playing;
        Logger::LogInfo("Playback played");
    }
}

// ok
void SoundSource::Pause() {
    if (state == State::Playing) {
        ma_engine_stop(&engine);
        state = Stopped;
        Logger::LogInfo("Playback paused");
    }
}

// Fix
void SoundSource::Stop() {
    ma_engine_stop(&engine);
    ma_engine_set_time(&engine, 0);
    state = Stopped;
    Logger::LogInfo("Playback stopped");
}

// Add volume
void SoundSource::AddVolume(float add) {
    ma_engine_set_volume(&engine, std::max(0.f, std::min(1.f, ma_engine_get_volume(&engine) + add)));
}

// Set volume
void SoundSource::SetVolume(float volume) {
    ma_engine_set_volume(&engine, volume);
}

// Get current volume
float SoundSource::GetVolume() {
    return ma_engine_get_volume(&engine);
}

SoundSource::State SoundSource::GetState() const {
    return state;
}

void SoundSource::OnDestroy() {
    ma_engine_uninit(&engine);
}