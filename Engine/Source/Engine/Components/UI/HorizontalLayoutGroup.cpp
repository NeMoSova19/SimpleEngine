#include <Engine/Components/UI/LayoutGroup.hpp>


void HorizontalLayoutGroup::OnEditable(IEventOnEditable::State s)
{
	if (s == IEventOnEditable::Move) return;
	if (gameObject.expired()) return;
	
	std::vector<std::shared_ptr<GameObject>> active_childrens;
	active_childrens.reserve(GetGameObject()->GetChildrens().size());
	for (auto u : GetGameObject()->GetChildrens()) {
		if (u->GetActive()) {
			active_childrens.push_back(u);
		}
	}
	size_t children_size = active_childrens.size();
	if (children_size == 0) return;

	Vector2 my_size = GetGameObject()->transform->GetSize();

	std::vector<float> tops(1), lefts;

	switch (settings)
	{
	case HorizontalLayoutGroup::FCFS:
	case HorizontalLayoutGroup::FCAS:
	{
		lefts.assign(cell_count, 0.f);
		break;
	}
	case HorizontalLayoutGroup::ACFS:
	case HorizontalLayoutGroup::ACAS:
	{
		lefts.assign(children_size, 0.f);
		break;
	}
	}
	lefts.emplace_back();

	// столбцы
	switch (settings)
	{
	case HorizontalLayoutGroup::CellSettings::FCAS:
		// адаптивный размер
	{
		for (size_t i = 1; i < lefts.size(); i++)
		{
			float max_cell_size = active_childrens[i - 1]->transform->GetWidth();
			lefts[i] = lefts[i - 1] + max_cell_size * percents[i - 1];
		}
	}
	break;
	case HorizontalLayoutGroup::CellSettings::FCFS:
		// фикс размер
	{
		for (size_t i = 1; i < lefts.size(); i++)
		{
			lefts[i] = lefts[i - 1] + cell_size.x * percents[i - 1];
		}
	}
	break;
	case HorizontalLayoutGroup::CellSettings::ACFS:
		// фикс размер фдапт кол-во
	{
		for (size_t i = 1; i < lefts.size(); i++)
		{
			lefts[i] = lefts[i - 1] + cell_size.x;
		}
	}
	break;
	case HorizontalLayoutGroup::CellSettings::ACAS:
		// адаптивный размер
	{
		for (size_t i = 1; i < lefts.size(); i++)
		{
			float max_cell_size = active_childrens[i - 1]->transform->GetWidth();
			lefts[i] = lefts[i - 1] + max_cell_size;
		}
	}
	break;
	}


	// строки
	// адаптивный размер
	{
		float max_cell_size = 0;
		for (size_t i = 1; i < tops.size(); i++)
		{
			max_cell_size = active_childrens[i - 1]->transform->GetHeight();
		}
		tops[0] = 0;
		tops.push_back(max_cell_size);
	}

	size_t
		left_count = lefts.size() - 1,
		top_count = 1;



	Vector2 total_size{ lefts.back() - lefts.front() + cell_shift * (left_count - 1), tops.back() - tops.front() };

	if (adaptive_width) {
		GetGameObject()->transform->SetWidth(total_size.x, Transform::Point::LU);
	}
	if (adaptive_height) {
		GetGameObject()->transform->SetHeight(total_size.y, Transform::Point::LU);
	}

	for (size_t i = 0; i < children_size; i++)
	{
		if (i >= left_count * top_count) return; // добавить отключение отображения
		size_t
			column = i % left_count,
			row = i / left_count;

		float shift_left = column * cell_shift;

		float
			width = lefts[column + 1] - lefts[column],
			height = tops[row + 1] - tops[row];

		float
			left = lefts[column] + shift_left,
			top = tops[row];

		Vector2 calc_pos{ left, top };
		Vector2 calc_shift{ 0, 0 };

		if ((int)alignment % 3 == 1) { // center
			calc_pos.x += width / 2;
		}
		else if ((int)alignment % 3 == 2) { // right
			calc_pos.x += width;
		}

		if ((int)alignment / 3 == 1) { // center
			calc_pos.y += height / 2;
		}
		else if ((int)alignment / 3 == 2) { // down
			calc_pos.y += height;
		}



		if ((int)total_alignment % 3 == 1) { // center
			calc_shift.x = (my_size.x - total_size.x) / 2;
		}
		else if ((int)total_alignment % 3 == 2) { // right
			calc_shift.x = my_size.x - total_size.x;
		}

		if ((int)total_alignment / 3 == 1) { // center
			calc_shift.y = (my_size.y - total_size.y) / 2;
		}
		else if ((int)total_alignment / 3 == 2) { // down
			calc_shift.y = my_size.y - total_size.y;
		}

		if (control_childrens) {
			active_childrens[i]->transform->SetSize({ width, height }, Transform::Point::LU);
		}
		active_childrens[i]->transform->SetLocalPosition(calc_pos + calc_shift, alignment, Transform::Point::LU);
	}


}

void HorizontalLayoutGroup::OnEditableChildren(IEventOnEditable::State stat)
{
	OnEditable(stat);
}

void HorizontalLayoutGroup::upd()
{
	OnEditable(IEventOnEditable::State::Both);
}


void HorizontalLayoutGroup::SetPersent(size_t i, float percent)
{
	percents.at(i) = percent;
	upd();
}

void HorizontalLayoutGroup::SetSettings(CellSettings rs)
{
	settings = rs;
	upd();
}

void HorizontalLayoutGroup::SetShift(float cs)
{
	cell_shift = cs;
	upd();
}

void HorizontalLayoutGroup::SetCount(size_t cc)
{
	cc = cc == 0 ? 1 : cc;
	cell_count = cc;
	if (percents.size() != cc) {
		percents.resize(cc, 1.f);
	}
	upd();
}
