#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <SFML/Graphics.hpp>
#include <Engine/Settings.hpp>

class SuperMouse {
public:
	VISUALIZER_DLL static void Init();
	VISUALIZER_DLL static void SetPos(Vector2);
	VISUALIZER_DLL static Vector2 DesktopPos();
	VISUALIZER_DLL static Vector2 WindowPos();
	VISUALIZER_DLL static Vector2 MappedPos();

	static inline bool skip_move{ false };
private:
	static inline Vector2 desk_pos, win_pos, map_pos;
};