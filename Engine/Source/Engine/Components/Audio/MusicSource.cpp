#pragma once
#include <Engine/Components/Audio/MusicSource.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Miniaudio/miniaudio.h>
#include <ImGUI/ImGUI.hpp>
#include <filesystem>
#include <algorithm>
#include <vector>
#include <map>


void SourceAudio::Awake() {
    engine.SetSpatialPosition(Vector2::zero);
    engine.SetVolume(0.3f);
    engine.SetMinDistance(300);
    engine.SetMaxDistance(800);
    auto& s = engine.AddSound("Audio/music2.mp3");
}

void SourceAudio::OnDraft(Draft& dr) {
    dr.SetColor(RGBA::Pink);
    dr.DrawCircleFrame(GetGameObject()->transform->GetPosition(), engine.minRadius);
    dr.DrawCircleFrame(GetGameObject()->transform->GetPosition(), engine.maxRadius);
}

void SourceAudio::OnEditable(EditData ed) {
    engine.SetSpatialPosition(GetGameObject()->transform->GetPosition());
}

void SourceAudio::OnGUI() {

    ImGui::Begin("Audio Player");


    // Отображение имени трека
    ImGui::Text("Track");
    float engine_pos = engine.GetCursorInSeconds();
    static float pos{ 0 };

    // Ползунок для отображения текущей позиции
    if (ImGui::SliderFloat("##Position", &engine_pos, 0.0f, 50.f, "Position: %.2f sec"))
    {
        pos = engine_pos;
    }
    if (ImGui::IsItemDeactivatedAfterEdit())
    {
        engine.SetCursorInMilliseconds(pos * 1000);
    }

    // Кнопки управления
    if (ImGui::Button("Start##0")) {
        engine.Start();
    }
    ImGui::SameLine();
    if (ImGui::Button("Pause##0")) {
        engine.Pause();
    }
    ImGui::SameLine();
    if (ImGui::Button("Stop##0")) {
        engine.Stop();
    }

    ImGui::NewLine();

    // P1
    if (ImGui::Button("Left##0")) {
        if (engine.sounds.front().GetGlobalLeftInPcmFrames() >= 48000) {
            engine.sounds.front().SetGlobalLeftInPcmFrames(engine.sounds.front().GetGlobalLeftInPcmFrames() - 48000);
        }
        else {
            engine.sounds.front().SetGlobalLeftInPcmFrames(0);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Right##0")) {
        engine.sounds.front().SetGlobalLeftInPcmFrames(engine.sounds.front().GetGlobalLeftInPcmFrames() + 48000);
    }
    ImGui::SameLine();
    ImGui::Text(std::format("P1 at {} sec", engine.sounds.front().GetGlobalLeftInPcmFrames() / 48000.f).c_str());




    // P2
    if (ImGui::Button("Left##1")) {
        if (engine.sounds.front().GetGlobalRightInPcmFrames() >= 48000) {
            engine.sounds.front().SetGlobalRightInPcmFrames(engine.sounds.front().GetGlobalRightInPcmFrames() - 48000);
        }
        else {
            engine.sounds.front().SetGlobalRightInPcmFrames(0);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Right##1")) {
        engine.sounds.front().SetGlobalRightInPcmFrames(engine.sounds.front().GetGlobalRightInPcmFrames() + 48000);
    }
    ImGui::SameLine();
    ImGui::Text(std::format("P2 at {} sec", engine.sounds.front().GetGlobalRightInPcmFrames() / 48000.f).c_str());




    // P3
    if (ImGui::Button("Left##2")) {
        if (engine.sounds.front().GetLocalLeftInPcmFrames() >= 48000) {
            engine.sounds.front().SetLocalLeftInPcmFrames(engine.sounds.front().GetLocalLeftInPcmFrames() - 48000);
        }
        else {
            engine.sounds.front().SetLocalLeftInPcmFrames(0);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Right##2")) {
        engine.sounds.front().SetLocalLeftInPcmFrames(engine.sounds.front().GetLocalLeftInPcmFrames() + 48000);
    }
    ImGui::SameLine();
    ImGui::Text(std::format("P3 at {} sec", engine.sounds.front().GetLocalLeftInPcmFrames() / 48000.f).c_str());




    // P4
    if (ImGui::Button("Left##3")) {
        if (engine.sounds.front().GetLocalRightInPcmFrames() >= 48000) {
            engine.sounds.front().SetLocalRightInPcmFrames(engine.sounds.front().GetLocalRightInPcmFrames() - 48000);
        }
        else {
            engine.sounds.front().SetLocalRightInPcmFrames(0);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Right##3")) {
        engine.sounds.front().SetLocalRightInPcmFrames(engine.sounds.front().GetLocalRightInPcmFrames() + 48000);
    }
    ImGui::SameLine();
    ImGui::Text(std::format("P4 at {} sec", engine.sounds.front().GetLocalRightInPcmFrames() / 48000.f).c_str());




    // P5
    if (ImGui::Button("Left##4")) {
        if (engine.sounds.front().GetCutLengthInPcmFrames() >= 48000) {
            engine.sounds.front().SetCutLengthInPcmFrames(engine.sounds.front().GetCutLengthInPcmFrames() - 48000);
        }
        else {
            engine.sounds.front().SetCutLengthInPcmFrames(0);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Right##4")) {
        engine.sounds.front().SetCutLengthInPcmFrames(engine.sounds.front().GetCutLengthInPcmFrames() + 48000);
    }
    ImGui::SameLine();
    ImGui::Text(std::format("P5 at {} sec", engine.sounds.front().GetCutLengthInPcmFrames() / 48000.f).c_str());




    // P6
    ImGui::Text(std::format("P6 at {} sec", engine.sounds.front().GetFullLengthInPcmFrames() / 48000.f).c_str());




    // Position
    if (ImGui::Button("Left##5")) {
        if (engine.sounds.front().GetPosition() >= 48000) {
            engine.sounds.front().SetPosition(engine.sounds.front().GetPosition() - 48000);
        }
        else {
            engine.sounds.front().SetPosition(0);
        }
    }
    ImGui::SameLine();
    if (ImGui::Button("Right##5")) {
        engine.sounds.front().SetPosition(engine.sounds.front().GetPosition() + 48000);
    }
    ImGui::SameLine();
    ImGui::Text(std::format("Position at {} sec", engine.sounds.front().GetPosition() / 48000.f).c_str());





    {
        ImGui::Text("Delete sounds:");
        size_t i{ 0 };
        auto it = engine.sounds.begin();
        for (; it != engine.sounds.end(); it++) {
            i++;
            if (ImGui::Button((it->name + "##" + std::to_string(i)).c_str())) {
                it->Destroy();
                break;
            }
            ImGui::SameLine();
        }
        ImGui::NewLine();
    }

    ImGui::End();
}
















void AudioListener::ConnectWith(std::shared_ptr<SourceAudio> sa) {
    listener.AddFor(&sa->engine);
}

void AudioListener::AddAngle(float ang) {
    angle += ang;
    listener.SetAngle(angle);
}

void AudioListener::OnEditable(EditData ed) {
    listener.SetPosition(GetGameObject()->transform->GetPosition());
}

void AudioListener::OnDraft(Draft& dr) {
    dr.SetColor(RGBA::PoisonGreen);
    dr.DrawCapsule(GetGameObject()->transform->GetPosition(), {20,40});
    dr.DrawRay(GetGameObject()->transform->GetPosition(), Vector2(cos(angle), -sin(angle)), 60);
}

















Engine::Engine()
{
    ma_engine_config conf = ma_engine_config_init();
    conf.noAutoStart = MA_TRUE;
    conf.listenerCount = MA_ENGINE_MAX_LISTENERS;

    auto result = ma_engine_init(&conf, &engine);
    if (result == MA_SUCCESS) return;

    throw Exception("ma_engine_init error code: " + std::to_string((size_t)result));
}

Engine::~Engine()
{
    ma_engine_stop(&engine);
    ma_engine_set_time_in_pcm_frames(&engine, 0);

    while (!sounds.empty()) {
        ma_sound_stop(&sounds.begin()->sound);
        ma_sound_seek_to_pcm_frame(&sounds.begin()->sound, 0);
        sounds.begin()->Destroy();
    }

    ma_engine_uninit(&engine);
}

Sound& Engine::AddSound(fs::path path) {
    if (!fs::exists(path)) {
        throw Exception("Specified path does not exist");
    }
    float a = .444f;
    auto& s = sounds.emplace_back(path, &engine, minRadius, maxRadius);
    // добавление на позицию курсора движка
    s.Init(&sounds);
    return s;
}

void Engine::SetSpatialPosition(Vector2 pos)
{
    pos /= 100.f;
    for (auto& u : sounds) {
        ma_sound_set_position(&u.sound, pos.x, pos.y, 0);
    }
}

void Engine::SetCursorInPcmFrames(ma_uint64 pos) {
    ma_engine_set_time_in_pcm_frames(&engine, pos);
    for (auto& u : sounds) {

        auto musicStart = u.GetGlobalLeftInPcmFrames();
        if (pos <= musicStart)
        {
            ma_sound_seek_to_pcm_frame(&u.sound, u.m_localStart);
            continue;
        }
        ma_sound_seek_to_pcm_frame(&u.sound, pos - musicStart + u.m_localStart);
    }
}

void Engine::SetVolume(float volume) {
    ma_engine_set_volume(&engine, volume);
}

float Engine::GetCursorInSeconds() {
    return ma_engine_get_time_in_milliseconds(&engine) / 1000.f;
}

void Engine::SetCursorInMilliseconds(ma_uint64 pos) {
    SetCursorInPcmFrames(ma_engine_get_sample_rate(&engine) * pos / 1000);
}

ma_uint32 Engine::GetSampleRate() {
    return ma_engine_get_sample_rate(&engine);
}

void Engine::Pause() {
    ma_engine_stop(&engine);
}

void Engine::Start() {
    ma_engine_start(&engine);
}

void Engine::Stop() {
    ma_engine_stop(&engine);
    ma_engine_set_time_in_pcm_frames(&engine, 0);
    for (auto& u : sounds) {
        ma_sound_seek_to_pcm_frame(&u.sound, u.m_localStart);
    }
}

void Engine::SetMinDistance(float radius)
{
    minRadius = radius;
    for (auto& u : sounds) {
        u.SetMinDistance(radius);
    }
}

void Engine::SetMaxDistance(float radius)
{
    maxRadius = radius;
    for (auto& u : sounds) {
        u.SetMaxDistance(radius);
    }
}









































Sound::Sound(fs::path path, ma_engine* engine, float minRadius, float maxRadius) // -ok-ok
	: m_engine(engine)
{
	if (!fs::exists(path)) {
		throw Exception("Specified path does not exist");
	}
	if (!engine) {
		throw Exception("Engine not initialized");
	}

	name = std::filesystem::path(path).filename().string();
	if (ma_sound_init_from_file(engine, path.string().c_str(), 0, 0, 0, &sound) != MA_SUCCESS) {
		throw Exception("ma_sound_init_from_file");
	}

	ma_sound_start(&sound);
	ma_sound_set_attenuation_model(&sound, ma_attenuation_model_linear);
	ma_sound_set_min_distance(&sound, minRadius / 100.f);
	ma_sound_set_max_distance(&sound, maxRadius / 100.f);

	if (ma_sound_get_length_in_pcm_frames(&sound, &m_globalLen) != MA_SUCCESS)
		m_globalLen = 0;
	m_globalEnd = m_globalLen;
}


void Sound::SetMinDistance(float radius)
{
	ma_sound_set_min_distance(&sound, radius / 100.f);
}
float Sound::GetMinDistance() {
	return ma_sound_get_min_distance(&sound) * 100.f;
}

void Sound::SetMaxDistance(float radius)
{
	ma_sound_set_max_distance(&sound, radius / 100.f);
}
float Sound::GetMaxDistance() {
	return ma_sound_get_max_distance(&sound) * 100.f;
}

////////////////// LOW LEVEL

ma_uint64 Sound::GetFullLengthInPcmFrames() { // get 6 -ok-ok
	return m_globalLen;
}

bool Sound::SetCutLengthInPcmFrames(ma_uint64 len) { // set 5 // -ok-ok-ok
	if (len > P6 - P3) {
		len = P6 - P3;
	}

	if (ma_node_set_state_time(&sound, ma_node_state_stopped, P1 + len) == MA_SUCCESS) {
		m_globalEnd = P1 + len;
		return true;
	}
	return false;
}

ma_uint64 Sound::GetCutLengthInPcmFrames() const { // get 5 -ok-ok
	return P5;
}

bool Sound::SetLocalRightInPcmFrames(ma_uint64 localTime) // set 4 -ok-ok-ok
{
	if (localTime < P3) {
		localTime = P3;
	}
	else if (localTime > P6) {
		localTime = P6;
	}

	if (ma_node_set_state_time(&sound, ma_node_state_stopped, P1 - P3 + localTime) == MA_SUCCESS) {
		m_globalEnd = P1 - P3 + localTime;
		return true;
	}
	return false;
}

ma_uint64 Sound::GetLocalRightInPcmFrames() const // get 4 -ok-ok
{
	return P4;
}

bool Sound::SetLocalLeftInPcmFrames(ma_uint64 localTime) // set 3 -ok-ok
{
	if (localTime > P6) {
		localTime = P6;
	}
	m_localStart = localTime;

	if (P2 > P1 - localTime + P6) {
		if (ma_node_set_state_time(&sound, ma_node_state_stopped, P1 - localTime + P6) == MA_SUCCESS) {
			m_globalEnd = P1 - localTime + P6;
		}
	}

	Update();
	return true;
}

ma_uint64 Sound::GetLocalLeftInPcmFrames() const // get 3 -ok-ok
{
	return P3;
}

bool Sound::SetGlobalRightInPcmFrames(ma_uint64 globalTime) // set 2 -ok-ok
{
	if (globalTime < P1) {
		globalTime = P1;
	}

	if (ma_node_set_state_time(&sound, ma_node_state_stopped, globalTime) == MA_SUCCESS) {
		m_globalEnd = globalTime;
		if (P4 > P6) {
			if (ma_node_set_state_time(&sound, ma_node_state_started, P2 - P6 - P3) == MA_SUCCESS) {
				m_globalStart = P2 - P6 - P3;
				return true;
			}
		}
		else return true;
	}
	return false;
}

ma_uint64 Sound::GetGlobalRightInPcmFrames() const // get 2 -ok-ok
{
	return P2;
}

bool Sound::SetGlobalLeftInPcmFrames(ma_uint64 globalTime) // set 1 -ok-ok
{
	if (globalTime > P2) {
		globalTime = P2;
	}

	if (ma_node_set_state_time(&sound, ma_node_state_started, globalTime) == MA_SUCCESS) {
		m_globalStart = globalTime;
		if (P4 > P6) {
			if (ma_node_set_state_time(&sound, ma_node_state_stopped, P6 - P3 + P1) == MA_SUCCESS) {
				m_globalEnd = P6 - P3 + P1;
			}
		}
	}
	return Update();
}

ma_uint64 Sound::GetGlobalLeftInPcmFrames() const // get 1 -ok-ok
{
	return P1;
}

// движение левой границы с обрезкой/добавлением начала без движения правой границы
bool Sound::SetLeftInPcmFrames(ma_uint64 globalTime) { // -ok
	ma_int64 delta = globalTime - P1;
	if (P2 - globalTime > P6 - P3)
	{
		globalTime = P2 + P3 - P6;
		delta = globalTime - P1;
	}

	if (!delta) return true;
	if (delta < 0) {
		if (m_localStart >= ma_uint64(-delta)) {
			m_localStart += delta;
			if (ma_node_set_state_time(&sound, ma_node_state_started, globalTime) == MA_SUCCESS) {
				m_globalStart = globalTime;
			}
			return true;
		}
		// start < -delta
		{
			if (globalTime >= m_localStart) {
				m_localStart = 0;
				if (ma_node_set_state_time(&sound, ma_node_state_started, globalTime - m_localStart) == MA_SUCCESS) {
					m_globalStart = globalTime - m_localStart;
				}
				return true;
			}
			// globalTime < start
			{
				m_localStart -= globalTime;
				if (ma_node_set_state_time(&sound, ma_node_state_started, 0) == MA_SUCCESS) {
					m_globalStart = 0;
				}
				return true;
			}
		}
	}
	// delta > 0
	{
		if (globalTime > P2) {
			globalTime = P2;
			delta = globalTime - P1;
		}

		m_localStart += delta;
		if (ma_node_set_state_time(&sound, ma_node_state_started, globalTime) == MA_SUCCESS) {
			m_globalStart = globalTime;
		}
		Update();
		return true;
	}
}

// движение правой границы с обрезкой/добавлением конца без движения левой границы
bool Sound::SetRightInPcmFrames(ma_uint64 globalEnd) { // -ok
	if (globalEnd < P1)
	{
		globalEnd = P1;
	}

	if (ma_node_set_state_time(&sound, ma_node_state_stopped, globalEnd) == MA_SUCCESS) {
		m_globalEnd = globalEnd;
		if (P4 > P6) {
			if (ma_node_set_state_time(&sound, ma_node_state_started, P2 - P6 - P3) == MA_SUCCESS) {
				m_globalStart = P2 - P6 - P3;
				return true;
			}
		}
		else return true;
	}
	return false;
}




bool Sound::SetPosition(ma_uint64 globalTime) { // -ok-ok
	auto delta = globalTime - P1;
	if (ma_node_set_state_time(&sound, ma_node_state_started, globalTime) == MA_SUCCESS) {
		m_globalStart = globalTime;
		if (ma_node_set_state_time(&sound, ma_node_state_stopped, P2 + delta) == MA_SUCCESS) {
			m_globalEnd += delta;
		}
	}
	return Update();
}

ma_uint64 Sound::GetPosition() {
	return m_globalStart;
}

////////////////// LOW LEVEL


bool Sound::SetGlobalLeftInMilliseconds(ma_uint64 globalTime) {
	return SetGlobalLeftInPcmFrames(ma_engine_get_sample_rate(m_engine) * globalTime);
}

//////////////////////


void Sound::Destroy() {
	ma_sound_uninit(&sound);
	engineListOfSounds->erase(engineIteratorOnSound);
}

void Sound::Init(std::list<Sound>* list) {
    engineListOfSounds = list;
    engineIteratorOnSound = --list->end();
}

bool Sound::Update()
{
    ma_uint64 engineFrame = ma_engine_get_time_in_pcm_frames(m_engine); // всегда надо

    if (engineFrame <= P1)
        return ma_sound_seek_to_pcm_frame(&sound, P3) == MA_SUCCESS;
    return ma_sound_seek_to_pcm_frame(&sound, engineFrame - P1 + P3) == MA_SUCCESS;
}





















Listener::~Listener() {
    for (auto u : engines) {
        ma_engine_listener_set_enabled(&u->engine, num, false);
    }
    engines.clear();
}

void Listener::AddFor(Engine* eng) {
    engines.emplace_back(eng);
    ma_engine_listener_set_enabled(&eng->engine, num, true);
}

void Listener::SetAngle(float angle) {
    for (auto u : engines) {
        ma_engine_listener_set_direction(&u->engine, num, cos(angle), 0, -sin(angle));
    }
}

void Listener::SetPosition(Vector2 pos) {
    pos /= 100.f;
    for (auto u : engines) {
        ma_engine_listener_set_position(&u->engine, num, pos.x, 0, pos.y);
    }
}