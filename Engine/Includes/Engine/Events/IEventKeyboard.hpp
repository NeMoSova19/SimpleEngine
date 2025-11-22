#pragma once
#include <Engine/Events/Events.hpp>
#include <Engine/Events/Event.hpp>
#include <unordered_set>

struct ENGINE_API KeysData
{
	std::unordered_set<Keyboard::Key> keys;
};

struct ENGINE_API KeyData {
	bool alt;
	bool shift;
	bool system;
	bool control;
	Keyboard::Key code;
};

struct ENGINE_API TextData {
	wchar_t unicode; // win1251
};