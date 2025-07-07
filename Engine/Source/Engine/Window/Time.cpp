#include <Engine/Window/Time.hpp>
#include <iostream>

void Time::Update() {
	frameStart = GetNowTime();
	delta = frameStart - prevTime;
}

void Time::Reset() {
	if (isUpperLimit) {
		prevTime = frameStart;
		return;
	}

	prevTime += dt;
}

void Time::UpdateFrameTime() {
	now = GetNowTime();
	_delta = now - ddd;
	ddd = now;

	history.emplace_front(_delta);
	total += history.front();

	if (history.size() > sampleHistory) {
		total -= history.back();
		history.pop_back();
	}
}

std::chrono::nanoseconds Time::GetSleepTime() const {
	if (disabled) return 0s;
	return dt - (GetNowTime() - prevTime);
}

bool Time::NeedUpdate() const {
	return disabled || delta >= dt;
}

bool Time::NeedUpdateForNow() const {
	return disabled || GetNowTime() - prevTime >= dt;
}

float Time::DeltaTimeSeconds() const
{
	return std::chrono::duration_cast<std::chrono::duration<float, std::ratio<1, 1>>>(delta).count();
}

std::chrono::nanoseconds Time::DeltaTimeForNow() const {
	return GetNowTime() - prevTime;
}

std::chrono::nanoseconds Time::DeltaTime() const {
	return delta; // total
}

bool Time::GetUpperLimit() const {
	return isUpperLimit;
}

void Time::SetUpperLimit(bool _b) {
	isUpperLimit = _b;
}

size_t Time::GetSampleSize() const {
	return sampleHistory;
}

void Time::SetSampleSize(size_t _ull) {
	sampleHistory = _ull;
}

void Time::SetFps(size_t fps) {
	if (!fps)
	{
		disabled = true;
		return;
	}
	disabled = false;

	dt = 1000000000ns / fps;
}

void Time::SetUpdateTime(std::chrono::nanoseconds time) {
	dt = time;
}

std::chrono::steady_clock::time_point Time::GetNowTime()
{
	return std::chrono::steady_clock::now();
}

std::chrono::nanoseconds Time::GetUpdateTime() const {
	return dt;
}

size_t Time::GetFpsNow() const {
	if (history.empty()) return 0;
	auto total_ms = std::chrono::duration_cast<std::chrono::milliseconds>(total).count();
	if (total_ms == 0) return 0;
	return 1000 * history.size() / total_ms;
}

std::chrono::nanoseconds Time::GetUpdateTimeNow() const {
	if (history.empty()) return 0ns;
	return total / history.size();
}

#include <Windows.h>
#pragma comment(lib, "winmm.lib")

Time::_::_() {
	timeBeginPeriod(1);
}
Time::_::~_() {
	timeEndPeriod(1);
}


Time updateTime, fixedUpdateTime, totalTime;