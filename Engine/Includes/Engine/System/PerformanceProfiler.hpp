#pragma once
#include <string>
#include <iostream>
#include <unordered_map>
#include <list>
#include <Engine/System/Time.hpp>

struct PerformanceProfiler {
	std::string event;
	float start;
	PerformanceProfiler(std::string event) : event(event) {
		start = Time::GetTotalTime();
	}

	~PerformanceProfiler()
	{
		data[event].Pull(Time::GetTotalTime() - start);
	}

	struct Data {
		void Pull(float time) {
			history.emplace_back(time);
			summ += time;
			while (history.size() > 100) {
				summ -= history.front();
				history.pop_front();
			}
		}

		float GetAvrTime() {
			if (history.empty()) return 0;
			return summ / history.size();
		}

		float summ{ 0.f };
		std::list<float> history;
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