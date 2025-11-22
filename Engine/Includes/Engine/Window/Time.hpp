#pragma once
#include <list>
#include <chrono>
#include <Engine/Settings.hpp>

using namespace std::chrono_literals;

struct ENGINE_API Time
{
	void Update();
	void UpdateFrameTime();
	void Reset();

	bool NeedUpdate() const;
	bool NeedUpdateForNow() const;

	float DeltaTimeSeconds() const;
	std::chrono::nanoseconds DeltaTimeForNow() const;
	std::chrono::nanoseconds DeltaTime() const;

	bool GetUpperLimit() const;
	size_t GetSampleSize() const;
	size_t GetFpsNow() const;
	std::chrono::nanoseconds GetUpdateTime() const;
	std::chrono::nanoseconds GetUpdateTimeNow() const;

	std::chrono::nanoseconds GetSleepTime() const;

	void SetUpperLimit(bool _b);
	void SetSampleSize(size_t _ull);
	void SetFps(size_t fps);
	void SetUpdateTime(std::chrono::nanoseconds time);

	static std::chrono::steady_clock::time_point GetNowTime();

private:
	std::chrono::steady_clock::time_point ddd{ GetNowTime() };
	std::chrono::steady_clock::time_point now{ GetNowTime() };
	std::chrono::nanoseconds _delta{ 0s };

	std::chrono::steady_clock::time_point prevTime  { GetNowTime() };
	std::chrono::steady_clock::time_point frameStart{ GetNowTime() };
	std::chrono::nanoseconds delta{ 0s };

	std::list<std::chrono::nanoseconds> history{};
	std::chrono::nanoseconds total{ 0 };
	std::chrono::nanoseconds dt{ 16500000ns };

	bool isUpperLimit{ true };
	size_t sampleHistory{ 100 };
	bool disabled{ false };

	static inline
		struct _ {
		_();
		~_();
	} __init_class__;
};


extern ENGINE_API Time updateTime, fixedUpdateTime, totalTime;