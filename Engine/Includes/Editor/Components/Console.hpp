#pragma once
#include <Engine/Core/Component.hpp>
#include <Editor/Settings.hpp>

struct EDITOR_API Console : public virtual GraphicComponent {

	void OnGUI() override;

	EMPTYCLASSREGISTER(Console)
}; 