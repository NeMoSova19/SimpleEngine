#pragma once
#include <Engine/Core/Component.hpp>
#include <Editor/Settings.hpp>

struct EDITOR_API InspectorGUI : public virtual GraphicComponent {
	void Awake() override;
	void OnGUI() override;
	void OnDestroy() override;

	EMPTYCLASSREGISTER(InspectorGUI)
};