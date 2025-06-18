#pragma once
#include <Engine/Core/Component.hpp>
#include <Miniaudio/miniaudio.h>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Debug/Exception.hpp>
#include <Engine/Core/Vector2.hpp>
#include <Engine/Core/Draft.hpp>

namespace fs = std::filesystem;

#define P1 m_globalStart
#define P2 m_globalEnd
#define P3 m_localStart
#define P5 P2 - P1
#define P4 P5 + P3
#define P6 m_globalLen

struct Sound;

struct Engine final {

	Engine();
	Engine(Engine&&) = default;
	Engine(Engine const&) = delete;

	~Engine();

	Sound& AddSound(fs::path);

	void SetSpatialPosition(Vector2 pos);

	void SetCursorInPcmFrames(ma_uint64 pos);

	void SetVolume(float volume);

	float GetCursorInSeconds();

	void SetCursorInMilliseconds(ma_uint64 pos);

	ma_uint32 GetSampleRate();

	void Pause();

	void Start();

	void Stop();

	void SetMinDistance(float radius);
	void SetMaxDistance(float radius);

	float minRadius{ 0 };
	float maxRadius{ 300 };
	ma_engine engine;
	std::list<Sound> sounds;
};

struct Sound {
	friend Engine;

	Sound(Sound const&) = delete;
	Sound(Sound&&) = default;

	Sound(fs::path path, ma_engine* engine, float minRadius, float maxRadius);

	void SetMinDistance(float radius);
	float GetMinDistance();

	void SetMaxDistance(float radius);
	float GetMaxDistance();

	////////////////// LOW LEVEL

	ma_uint64 GetFullLengthInPcmFrames();

	bool SetCutLengthInPcmFrames(ma_uint64 len);

	ma_uint64 GetCutLengthInPcmFrames() const;

	bool SetLocalRightInPcmFrames(ma_uint64 localTime);

	ma_uint64 GetLocalRightInPcmFrames() const;

	bool SetLocalLeftInPcmFrames(ma_uint64 localTime);

	ma_uint64 GetLocalLeftInPcmFrames() const;

	bool SetGlobalRightInPcmFrames(ma_uint64 globalTime);

	ma_uint64 GetGlobalRightInPcmFrames() const;

	bool SetGlobalLeftInPcmFrames(ma_uint64 globalTime);

	ma_uint64 GetGlobalLeftInPcmFrames() const;

	// движение левой границы с обрезкой/добавлением начала без движения правой границы
	bool SetLeftInPcmFrames(ma_uint64 globalTime);

	// движение правой границы с обрезкой/добавлением конца без движения левой границы
	bool SetRightInPcmFrames(ma_uint64 globalEnd);

	bool SetPosition(ma_uint64 globalTime);

	ma_uint64 GetPosition();

	////////////////// LOW LEVEL

	bool SetGlobalLeftInMilliseconds(ma_uint64 globalTime);

	void Destroy();

	Text name{ "untitled" };
	ma_sound sound{};
private:
	ma_engine* m_engine;
	ma_uint64 m_localStart{ 0 };
	ma_uint64 m_globalStart{ 0 };
	ma_uint64 m_globalEnd{ 0 };
	ma_uint64 m_globalLen{ 0 };

	std::list<Sound>* engineListOfSounds{};
	std::list<Sound>::iterator engineIteratorOnSound{};


	void Init(std::list<Sound>* list);

	bool Update();
};

struct Listener {

	~Listener();

	void AddFor(Engine* eng);

	void SetAngle(float angle);

	void SetPosition(Vector2 pos);


	ma_uint32 num{ gNum++ };
	std::list<Engine*> engines;
private:
	static inline ma_uint32 gNum{ 0 };
};


struct SourceAudio : public virtual GraphicComponent, public virtual ITransformEditableHandler {

	void Awake() override;

	void OnDraft(Draft& dr) override;

	void OnEditable(EditData ed) override;

	void OnGUI() override;
	
	Engine engine;

	CLASSREGISTER1(SourceAudio)
		PATHFORCOMPONENT("Audio/")
	ADDBASES(SourceAudio, GraphicComponent)
	DEFINEVAR(SourceAudio, engine)
	CLASSREGISTER2(SourceAudio)
};

struct AudioListener : public virtual GraphicComponent, public virtual ITransformEditableHandler {

	void ConnectWith(std::shared_ptr<SourceAudio> sa);

	void AddAngle(float ang);

	void OnEditable(EditData ed) override;

	void OnDraft(Draft& dr) override;

	Listener listener;
	float angle = 0;

	CLASSREGISTER1(AudioListener)
		PATHFORCOMPONENT("Audio/")
	ADDBASES(AudioListener, GraphicComponent)
	DEFINEVAR(AudioListener, angle)
	DEFINEVAR(AudioListener, listener)
	CLASSREGISTER2(AudioListener)
};