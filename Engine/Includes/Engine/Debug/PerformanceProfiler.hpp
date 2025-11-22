#pragma once
#include <string>
#include <iostream>
#include <unordered_map>
#include <list>
#include <Engine/Window/Time.hpp>

struct ENGINE_API PerformanceProfiler {
	std::string event;
	std::chrono::steady_clock::time_point start;
	
	PerformanceProfiler(std::string event) : event(event) {
		start = Time::GetNowTime();
	}

	~PerformanceProfiler()
	{
		data[event].Pull(Time::GetNowTime() - start);
	}

	struct Data {
		void Pull(std::chrono::nanoseconds time) {
			history.emplace_back(time);
			sum += time;
			if (history.size() > 100) {
				sum -= history.front();
				history.pop_front();
			}
		}

		float GetAvrTime() {
			if (history.empty()) return 0;
			return sum.count() / history.size() / 1000000000.f;
		}

		std::chrono::nanoseconds sum{ 0ms };
		std::list<std::chrono::nanoseconds> history;
	};

	static void Print() {
		std::cout << "PerformanceProfiler data:\n";
		for (auto& [key, val] : data) {
			float avr = val.GetAvrTime();
			std::cout << "  Average for " << key << ": " << avr << '\n';
		}
	}

	static inline std::unordered_map<std::string, Data> data;
};