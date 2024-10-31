#pragma once
#include "Resource.hpp"
#include <Engine/Audio/miniaudio.h>
#include <iostream>

class AudioResource : public Resource {
public:
    AudioResource() {
        ma_result result = ma_engine_init(nullptr, &engine);
        if (result != MA_SUCCESS) {
            throw std::runtime_error("Failed to initialize audio engine");
        }
    }

    ~AudioResource() {
        ma_engine_uninit(&engine);
    }

    void Load(const std::filesystem::path& path) override {
        ma_decoder_config config = ma_decoder_config_init(ma_format_s16, 2, 44100);
        ma_result result = ma_decoder_init_file(path.string().c_str(), &config, &decoder);
        if (result != MA_SUCCESS) {
            throw std::runtime_error("Failed to load audio file");
        }

        //result = ma_decoder_get_data_format(&decoder, &audioFormat);
        //if (result != MA_SUCCESS) {
        //    throw std::runtime_error("Failed to get audio format");
        //}
    }

    void Save(const std::filesystem::path& path) override {
        // Сохранение аудиофайла не реализовано
        throw std::runtime_error("Saving audio files is not implemented");
    }

    void Release() override {
        ma_decoder_uninit(&decoder);
    }

    std::shared_ptr<Resource> Clone() const override {
        auto clone = std::make_shared<AudioResource>();
        // Клонирование аудио-данных не реализовано
        // TODO: Добавить клонирование аудио-данных
        return clone;
    }

    void Play() {
        ma_data_converter_config converterConfig = ma_data_converter_config_init(audioFormat, ma_format_s16, 2);
        ma_data_converter converter;
        ma_result result = ma_data_converter_init(&converterConfig, &converter);
        if (result != MA_SUCCESS) {
            throw std::runtime_error("Failed to initialize data converter");
        }
        result = ma_engine_play_sound(&engine, NULL, NULL, &decoder, &converter);
        if (result != MA_SUCCESS) {
            throw std::runtime_error("Failed to play audio");
        }
    }

private:
    ma_engine engine;
    ma_decoder decoder;
    ma_format audioFormat;
};