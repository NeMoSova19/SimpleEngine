#pragma once
#include <Engine/System/Component.hpp>


struct ViewportGUI : public virtual GraphicComponent {
	void Awake() override;
	void OnGUI() override;
	void OnDestroy() override;

	EMPTYCLASSREGISTER(ViewportGUI)
};
