//#pragma once
//#include <Engine/System/Component.hpp>
//#include <Miniaudio/miniaudio.h>
//#include <Engine/System/Logger.hpp>
//#include <Engine/Resources/AudioResource.hpp>
//
//// Препроцессинг, для длинных звуков
//struct MusicSource : virtual Component {
//	ma_decoder decoder;
//	ma_engine engine;
//	ma_sound sound;  // звуковой объект miniaudio
//	std::shared_ptr<AudioResource> resource;
//	ma_device device;  // Устройство воспроизведения
//	std::string filePath; // путь к аудио файлу
//	void Awake() override;
//
//	enum State {
//		Playing, Paused, Stopped
//	};
//
//	State state = Stopped; // Текущее состояние воспроизведения
//
//
//	void Load(std::shared_ptr<AudioResource> resource);
//
//	void Play();
//	void Pause();
//	void Stop();
//
//	void Replay();
//
//	void SetRepeat(bool b = true);
//	bool GetRepeat() const;
//
//	void SetCurrentTime(float seconds);
//	float GetCurrentTime();
//
//	float GetDuration() const;
//
//	void SetSpeed(float speed);
//
//	float GetSpeed() const;
//
//
//
//	void SetVolume(float volume);  // Устанавливает громкость (0.0 - 1.0)
//	float GetVolume() const;       // Возвращает текущую громкость
//
//	void SetBalance(float balance); // Баланс левого и правого канала (-1.0 для левого, 1.0 для правого)
//	float GetBalance() const;       // Возвращает текущий баланс
//
//	State GetState();
//
//
//
//	void OnDestroy() override;
//private:
//	static void data_callback(ma_device* pDevice, void* pOutput, const void* pInput, ma_uint32 frameCount);
//};
//
//extern void TestMusicSource();