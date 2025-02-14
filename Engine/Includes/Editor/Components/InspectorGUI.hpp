#pragma once
#include <Engine/System/Component.hpp>


struct InspectorGUI : public virtual GraphicComponent {
	void Awake() override;
	void OnGUI() override;
	void OnDestroy() override;

	EMPTYCLASSREGISTER(InspectorGUI)
};