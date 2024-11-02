#pragma once
#include <Engine/Components/2D/Drawers.hpp>

struct Statistics : virtual Component, virtual GraphicBase {
	void OnGUI() override;
};