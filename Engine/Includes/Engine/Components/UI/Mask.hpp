#pragma once
#include <Engine/System/Component.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <Engine/Settings.hpp>

class VISUALIZER_DLL Mask: public Component
{
public:
	void SetPadding(float left, float top, float right, float bottom);
	void Update() override;
	void RUpdate() override;
	sf::FloatRect GetRect() const;
	static sf::FloatRect Combine(sf::FloatRect fr1, sf::FloatRect fr2);
private:
	float left_p{ 0 }, top_p{ 0 }, right_p{ 0 }, bottom_p{ 0 };

public:
	virtual size_t GetHash() { return typeid(Mask).hash_code(); }
private:
	static int ini();
	static inline int _{ ini() };
};

