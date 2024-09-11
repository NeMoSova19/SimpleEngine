#pragma once
#include <deque>
#include <SFML/System/Clock.hpp>
#include <SFML/System/Time.hpp>
#include <Engine/Settings.hpp>

class VISUALIZER_DLL Time
{
public:
	static float GetElapsedTime();
	static float GetTotalTime();
	static size_t GetFPS();
	
	static void Init();
	static void Update();
private:
	static inline sf::Clock clock;
	static inline sf::Time time;
	static inline sf::Clock total_clock;

	static inline double total{ 0 };
	static inline int max_cnt{ 100 };
	static inline std::deque<int> deq;
};

