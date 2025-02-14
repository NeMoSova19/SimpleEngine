#pragma once
#include <Engine/System/Component.hpp>


struct AllComponentsGUI : public virtual GraphicComponent {
	void Awake() override;
	void OnGUI() override;
	void OnDestroy() override;

	EMPTYCLASSREGISTER(AllComponentsGUI)
};