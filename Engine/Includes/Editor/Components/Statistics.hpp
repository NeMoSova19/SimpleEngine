#pragma once
#include <Engine/System/Component.hpp>

struct Statistics : public virtual GraphicComponent {
	void OnGUI() override;

	EMPTYCLASSREGISTER(Statistics)
};