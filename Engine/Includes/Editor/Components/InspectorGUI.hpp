#pragma once
#include <Engine/Core/Component.hpp>


struct InspectorGUI : public virtual GraphicComponent {
	void Awake() override;
	void OnGUI() override;
	void OnDestroy() override;

	EMPTYCLASSREGISTER(InspectorGUI)
};