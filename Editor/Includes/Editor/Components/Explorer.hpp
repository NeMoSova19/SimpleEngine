#pragma once
#include <Engine/System/Component.hpp>

struct Explorer : public Component
{
	void OnCreate();

private:
	GameObject* top_bar{ nullptr }, * workspace{ nullptr }, *list{ nullptr };
}; 

