#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/Audio/miniaudio.h>
#include <Engine/System/Logger.hpp>

struct AudioSource : virtual Component 
{
	ma_engine engine;


	void Awake() override {
		ma_result result;

		result = ma_engine_init(NULL, &engine);
		if (result != MA_SUCCESS) {
			Logger::LogErr("MiniAudio engine not init");
			return;
		}

		//ma_engine_play_sound(&engine, "Audio/music.mp3", NULL);
		//ma_engine_set_volume(&engine, 0.05f);
	}

	void OnDestroy() override {
		ma_engine_uninit(&engine);
	}
};