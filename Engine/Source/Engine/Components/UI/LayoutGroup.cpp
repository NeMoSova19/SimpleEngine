#include <Engine/Components/UI/LayoutGroup.hpp>
#include <Engine/Components/2D/Transform.hpp>

void LayoutGroup::SetAlignment(Transform::Point a)
{
	alignment = a;
	upd();
}

void LayoutGroup::SetTotalAlignment(Transform::Point a)
{
	total_alignment = a;
	upd();
}

void LayoutGroup::SetCellSize(Vector2 cs)
{
	cell_size = cs;
	upd();
}
void LayoutGroup::SetCellWidth(float cs)
{
	cell_size.x = cs;
	upd();
}
void LayoutGroup::SetCellHeight(float cs)
{
	cell_size.y = cs;
	upd();
}

void LayoutGroup::SetAdaptive(bool width, bool height)
{
	adaptive_width = width;
	adaptive_height = height;
	upd();
}

void LayoutGroup::SetAdaptiveWidth(bool width)
{
	adaptive_width = width;
	upd();
}

void LayoutGroup::SetAdaptiveHeight(bool height)
{
	adaptive_height = height;
	upd();
}

void LayoutGroup::SetControlChildrens(bool c)
{
	control_childrens = c;
	upd();
}


int LayoutGroup::ini()
{
	return 0;
};