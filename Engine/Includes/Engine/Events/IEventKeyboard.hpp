#pragma once
#include <Engine/Events/Events.hpp>
#include <Engine/Events/Event.hpp>
#include <unordered_set>

struct KeysData 
{
	std::unordered_set<Keyboard::Key> keys;
};

struct KeyData {
	bool alt;
	bool shift;
	bool system;
	bool control;
	Keyboard::Key code;
};

struct TextData {
	wchar_t unicode; // win1251
};