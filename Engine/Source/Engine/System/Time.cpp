#include <Engine/System/Time.hpp>
#include <cmath>

float Time::GetDeltaTime()
{
    return time.asSeconds();
}

float Time::GetTotalTime()
{
    return total_clock.getElapsedTime().asSeconds();
}

size_t Time::GetFPS()
{
    return (size_t)std::llround(total/history.size());
}

void Time::Init()
{
	clock.restart();
	total_clock.restart();
}

void Time::Update()
{
    time = clock.getElapsedTime();
    clock.restart();

	int f = std::lround(1.f / time.asSeconds());

	if (f < 0)f = 0;

	history.emplace_back(f);
	total += f;
	if (history.size() > max_cnt) {
		total -= history.front();
		history.pop_front();
	}
}
