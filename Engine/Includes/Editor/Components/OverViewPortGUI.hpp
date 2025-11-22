#pragma once
#include <Engine/Core/Component.hpp>
#include <Editor/Settings.hpp>

struct EDITOR_API OverViewPortGUI : public virtual GraphicComponent {
	void Awake() override;
	void OnGUI() override;
	void OnDestroy() override;

	static inline bool physicsActive{ false };
	static inline bool pause{ false };
	static inline bool steps{ false };

	EMPTYCLASSREGISTER(OverViewPortGUI)
};