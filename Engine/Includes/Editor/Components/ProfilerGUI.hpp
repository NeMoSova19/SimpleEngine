#pragma once
#include <Engine/Core/Component.hpp>
#include <Editor/Settings.hpp>

struct EDITOR_API ProfilerGUI : public virtual GraphicComponent
{
	void Awake() override;

	void OnGUI() override;

	EMPTYCLASSREGISTER(ProfilerGUI)
};