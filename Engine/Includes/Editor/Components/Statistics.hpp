#pragma once
#include <Engine/Core/Component.hpp>

struct Statistics : public virtual GraphicComponent {
	void OnGUI() override;

	EMPTYCLASSREGISTER(Statistics)
};