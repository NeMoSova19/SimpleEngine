#pragma once
#include <Engine/Core/Component.hpp>

struct ProfilerGUI : public virtual GraphicComponent
{
	void Awake() override;

	void OnGUI() override;

	EMPTYCLASSREGISTER(ProfilerGUI)
};