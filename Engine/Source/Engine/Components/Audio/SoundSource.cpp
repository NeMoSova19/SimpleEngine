#pragma once
#include <Engine/Core/Component.hpp>
#include <Miniaudio/miniaudio.h>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Components/Audio/SoundSource.hpp>

// Initialize audio engine
void SoundSource::Awake() {
    ma_result result = ma_engine_init(NULL, &engine);
    if (result != MA_SUCCESS) {
        Logger::LogErr("Failed to initialize MiniAudio engine.");
        return;
    }
    ma_engine_set_volume(&engine, volume);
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
    ma_engine_set_volume(&engine, volume);

    // Сбрасываем состояние
    state = State::Stopped;

    Logger::LogInfo("All sounds have been unloaded and the engine has been reset.");
}

bool SoundSource::Load(const std::filesystem::path& path) {
    filePath = AudioFile::LoadFileObject<AudioFile>(path);
    ma_result result = ma_engine_play_sound(&engine, path.string().c_str(), NULL);
    if (result != MA_SUCCESS) {
        Logger::LogErr("Failed to play sound");
        return false;
    }
    //ma_engine_start(&engine);
    //ma_engine_stop(&engine);
    state = State::Stopped;
    isPlayed = false;

    return true;
}

// ok
void SoundSource::Play() {
    if (state != State::Playing) {
        ma_engine_start(&engine);
        state = Playing;
        isPlayed = true;
        Logger::LogInfo("Playback played");
    }
}

// ok
void SoundSource::Pause() {
    if (state == State::Playing) {
        ma_engine_stop(&engine);
        state = Stopped;
        isPlayed = false;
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
    this->volume = volume;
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

void SoundSource::FilePathSetter(std::shared_ptr<AudioFile> f)
{
    Unload();

    if (!f) return;

    filePath = f;
    ma_result result = ma_engine_play_sound(&engine, filePath->GetPathToAudio().string().c_str(), NULL);
    if (result != MA_SUCCESS) {
        Logger::LogErr("Failed to play sound");
        return;
    }
    //ma_engine_s(&engine);
    state = State::Stopped;
}

void SoundSource::SetState(bool is_played)
{
    if (is_played) {
        ma_engine_start(&engine);
        isPlayed = is_played;
        state = State::Playing;
    }
    else {
        ma_engine_stop(&engine);
        isPlayed = is_played;
        state = State::Stopped;
    }
}

std::shared_ptr<AudioFile> AudioFile::Create()
{
    return std::shared_ptr<AudioFile>(new AudioFile);
}

const fs::path& AudioFile::GetPathToAudio() const
{
    return pathToAudio;
}

void AudioFile::LoadFromFile()
{
    pathToAudio = GetPath();
}

void AudioFile::SaveToFile()
{
    
}


void AudioFile::inspectorViewPtr(Type& var, std::string name, size_t id) 
{
    std::shared_ptr<SharedObject_> obj = var.CastToSharedObject();
    std::shared_ptr<AudioFile> fileObj = std::dynamic_pointer_cast<AudioFile>(obj);
    size_t ptr_id = var.GetAddress();

    if (fileObj)
    {
        if (ImGui::Button(std::format("{}##{}", fileObj->GetPath().filename().string(), ptr_id).c_str())) {
            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
        }
    }
    else
    {
        if (ImGui::Button(std::format("None [{}]##{}", var.type->pointer_type_name, ptr_id).c_str())) {
            ImGui::OpenPopup(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str());
        }
    }

    if (ImGui::BeginPopupModal(std::format("Select object [{}]##{}", var.type->pointer_type_name, ptr_id).c_str(), NULL, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings)) {

        ImGui::BeginChild(std::format("ObjectList", ptr_id).c_str(), ImVec2(400, 300), true);
        if (ImGui::Button(std::format("None", ptr_id).c_str())) {
            if (var._setter) {
                var._setter->Apply({ Type::GetTypeTemp((void*)id), Type::GetTypeTemp(std::shared_ptr<AudioFile>(nullptr)) });
            }
            else {
                var.ResetShared();
            }
            ImGui::EndChild();
            ImGui::CloseCurrentPopup();
            ImGui::EndPopup();
            return;
        }

        // сделать кеш результатов и пересчитывать при обновлении файловой системы
        ResourceManager::IterateOverAllProjectFiles({ ".mp3", ".wav", ".ogg"},
            [&](fs::path p)
            {
                if (ImGui::Button(std::format("{}##{}", p.string(), ptr_id).c_str())) {
                    if (var._setter) {
                        var._setter->Apply({ Type::GetTypeTemp((void*)id), Type::GetTypeTemp(FileObject::LoadFileObject<AudioFile>(p)) });
                    }
                    else {
                        var.ResetShared(FileObject::LoadFileObject<AudioFile>(p));
                    }
                    ImGui::CloseCurrentPopup();
                }
            }
        );

        ImGui::EndChild();

        if (ImGui::Button("Close")) {
            ImGui::CloseCurrentPopup();
        }

        ImGui::EndPopup();
    }
}