#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Settings.hpp>
#include <Engine/Core/Rect.hpp>

class ENGINE_API Mask : public Component
{
public:
	void SetPadding(float left, float top, float right, float bottom);
	//void Update() override;
	//void RUpdate() override;
	Rect GetRect() const;
	static Rect Combine(Rect fr1, Rect fr2);
private:
	float left_p{ 0 }, top_p{ 0 }, right_p{ 0 }, bottom_p{ 0 };

	CLASSREGISTER1(Mask)
	PATHFORCOMPONENT("UI/")
	CLASSREGISTER2
};

