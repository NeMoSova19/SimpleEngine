#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/UI/Mask.hpp>
//#include <Engine/Window/Windower.hpp>

void Mask::SetPadding(float left, float top, float right, float bottom)
{
	left_p = left;
	top_p = top;
	right_p = right;
	bottom_p = bottom;
}

//void Mask::Update()
//{
//	sf::FloatRect ir(*GetGameObject()->transform);
//	ir.left += left_p;
//	ir.top += top_p;
//	ir.width -= left_p + right_p;
//	ir.height -= top_p + bottom_p;
//	Windower::PushMask(ir);
//}
//
//void Mask::RUpdate()
//{
//	Windower::PopMask();
//}

Rect Mask::GetRect() const
{
	return gameObject.lock()->transform->GetRect();
}

Rect Mask::Combine(Rect fr1, Rect fr2)
{
	float l1, r1, t1, d1, w1, h1;
	float l2, r2, t2, d2, w2, h2;

	l1 = fr1.left;
	r1 = fr1.right;
	t1 = fr1.top;
	d1 = fr1.bottom;
	w1 = r1 - l1;
	h1 = d1 - t1;

	l2 = fr2.left;
	r2 = fr2.right;
	t2 = fr2.top;
	d2 = fr2.bottom;
	w2 = r2 - l2;
	h2 = d2 - t2;

	auto [l_min, l_max] = std::minmax(l1, l2);
	auto [r_min, r_max] = std::minmax(r1, r2);
	auto [t_min, t_max] = std::minmax(t1, t2);
	auto [d_min, d_max] = std::minmax(d1, d2);

	if (r_max - l_min <= w1 + w2) {
		if (d_max - t_min <= h1 + h2) {
			return { l_max,t_max,r_min - l_max,d_min - t_max };
		}
	}
	return { 0,0,0,0 };
}