#pragma once
#include <Engine/System/Component.hpp>

struct OverViewPortGUI : public virtual GraphicComponent {
	void Awake() override;
	void OnGUI() override;
	void OnDestroy() override;

	static inline bool physicsActive{ false };
	static inline bool pause{ false };

	EMPTYCLASSREGISTER(OverViewPortGUI)
};