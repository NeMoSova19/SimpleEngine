#pragma once
#include <Engine/Components/2D/Drawers.hpp>

struct ProfilerGUI : Component, GraphicBase
{
	void Awake() override;

	void OnGUI() override;
};