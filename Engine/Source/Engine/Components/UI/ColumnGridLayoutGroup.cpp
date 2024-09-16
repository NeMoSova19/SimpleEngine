#include <Engine/Components/UI/LayoutGroup.hpp>
#include <Engine/Events/IEventOnEditable.hpp>


void ColumnGridLayoutGroup::OnEditable(IEventOnEditable::State s)
{
	if (s == IEventOnEditable::Move) return;
	if (gameObject.expired()) return;
	//std::cout << "OnEditable2\n";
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

	std::vector<float> lefts;
	std::vector<float> tops;

	switch ((int)rowSettings << 2 | (int)columnSettings)
	{
	case 0b0000: // 0 & 0
	case 0b0010: // 0 & 2
	case 0b1000: // 2 & 0
	case 0b1010: // 2 & 2
		// больше чем m*n плиток не отобразится 
	{
		size_t need_y = (size_t)ceilf(children_size / (float)cell_count.x);
		lefts.assign(cell_count.x, 0.f);
		tops.assign(cell_count.y >= need_y ? cell_count.y : need_y, 0.f);
	}
	break;
	case 0b0001: // 0 & 1
	case 0b1001: // 2 & 1
	case 0b0011: // 0 & 3
	case 0b1011: // 2 & 3
		// фикс кол-во строк и бесконечное кол-во столбцов, заполнение по столюцам справа налево
	{
		tops.assign(cell_count.y, 0.f);
		lefts.assign((size_t)ceilf(children_size / (float)cell_count.y), 0.f);
	}
	break;
	case 0b0100: // 1 & 0
	case 0b0110: // 1 & 2
	case 0b1110: // 3 & 2
	case 0b1100: // 3 & 0
		// фикс кол-во столбцов и бесконечное кол-во строк, заполнение по строкам сверху вниз
	{
		lefts.assign(cell_count.x, 0.f);
		tops.assign((size_t)ceilf(children_size / (float)cell_count.x), 0.f);
	}
	break;
	case 0b0101: // 1 & 1
	case 0b0111: // 1 & 3
	case 0b1111: // 3 & 3
	case 0b1101: // 3 & 1
		// заполнение с учетом размера родителя
	{
		size_t l, t;

		size_t w = size_t(my_size.x / cell_size.x);
		l = children_size >= w ? w : children_size;
		l = l <= 0 ? 1 : l;

		size_t h1 = (children_size - 1) / l + 1; // текущее
		t = h1;

		lefts.assign(l, 0.f);
		tops.assign(t, 0.f);
	}
	break;
	}
	lefts.emplace_back();
	tops.emplace_back();


	// столбцы
	switch (columnSettings)
	{
	case ColumnGridLayoutGroup::CellSettings::FCAS:
		// адаптивный размер
	{
		for (size_t i = 1; i < lefts.size(); i++)
		{
			float max_cell_size = 0;
			for (size_t j = 0; j * lefts.size() + i - 1 < children_size; j++)
			{
				max_cell_size = std::max(max_cell_size, active_childrens[j * lefts.size() + i - 1]->transform->GetWidth());
			}
			lefts[i] = lefts[i - 1] + max_cell_size * percents_column[i - 1];
		}
	}
	break;
	case ColumnGridLayoutGroup::CellSettings::FCFS:
		// фикс размер
	{
		for (size_t i = 1; i < lefts.size(); i++)
		{
			lefts[i] = lefts[i - 1] + cell_size.x * percents_column[i - 1];
		}
	}
	break;
	case ColumnGridLayoutGroup::CellSettings::ACFS:
		// фикс размер фдапт кол-во
	{
		for (size_t i = 1; i < lefts.size(); i++)
		{
			lefts[i] = lefts[i - 1] + cell_size.x;
		}
	}
	break;
	//case ColumnGridLayoutGroup::CellSettings::ACAS:
	//	// адаптивный размер
	//{
	//	for (size_t i = 1; i < lefts.size(); i++)
	//	{
	//		float max_cell_size = 0;
	//		for (size_t j = 0; j * lefts.size() + i - 1 < children_size; j++)
	//		{
	//			max_cell_size = std::max(max_cell_size, active_childrens[j * lefts.size() + i - 1]->transform->GetWidth());
	//		}
	//		lefts[i] = lefts[i - 1] + max_cell_size;
	//	}
	//}
	break;
	}


	// строки
	switch (rowSettings)
	{
	case ColumnGridLayoutGroup::CellSettings::FCAS:
		// адаптивный размер
	{
		for (size_t i = 1; i < tops.size(); i++)
		{
			float max_cell_size = 0;
			for (size_t j = 0; j < lefts.size() && (i - 1) * lefts.size() + j < children_size; j++)
			{
				max_cell_size = std::max(max_cell_size, active_childrens[(i - 1) * lefts.size() + j]->transform->GetHeight());
			}
			tops[i] = tops[i - 1] + max_cell_size * percents_row[i - 1];
		}
	}
	break;
	case ColumnGridLayoutGroup::CellSettings::FCFS:
		// фикс размер
	{
		for (size_t i = 1; i < tops.size(); i++)
		{
			tops[i] = tops[i - 1] + cell_size.y * percents_row[i - 1];
		}
	}
	break;
	case ColumnGridLayoutGroup::CellSettings::ACFS:
		// фикс размер фдапт кол-во
	{
		for (size_t i = 1; i < tops.size(); i++)
		{
			tops[i] = tops[i - 1] + cell_size.y;
		}
	}
	break;
	//case ColumnGridLayoutGroup::CellSettings::ACAS:
	//	// адаптивный размер
	//{
	//	for (size_t i = 1; i < tops.size(); i++)
	//	{
	//		float max_cell_size = 0;
	//		for (size_t j = 0; j < lefts.size() && (i - 1) * lefts.size() + j < children_size; j++)
	//		{
	//			max_cell_size = std::max(max_cell_size, active_childrens[(i - 1) * lefts.size() + j]->transform->GetHeight());
	//		}
	//		tops[i] = tops[i - 1] + max_cell_size;
	//	}
	//}
	break;
	}

	size_t
		left_count = lefts.size() - 1,
		top_count = tops.size() - 1;

	//// столбцы end
	//switch (columnSettings)
	//{
	//case ColumnGridLayoutGroup::CellSettings::FCAS:
	//	// адаптивный размер
	//{
	//	size_t i = left_count;
	//	float max_cell_size = 0;
	//	for (size_t j = 0; j * left_count + i - 1 < children_size; j++)
	//	{
	//		max_cell_size = std::max(max_cell_size, active_childrens[j * left_count + i - 1]->transform->GetWidth());
	//	}
	//	lefts.push_back(lefts[i - 1] + max_cell_size * percents_column[i - 1]);
	//}
	//break;
	//case ColumnGridLayoutGroup::CellSettings::FCFS:
	//	// фикс размер
	//{
	//	size_t i = left_count;
	//	lefts.push_back(lefts[i - 1] + cell_size.x * percents_column[i - 1]);
	//}
	//break;
	//case ColumnGridLayoutGroup::CellSettings::ACFS:
	//	// фикс размер фдапт кол-во
	//{
	//	size_t i = left_count;
	//	lefts.push_back(lefts[i - 1] + cell_size.x);
	//}
	//break;
	//case ColumnGridLayoutGroup::CellSettings::ACAS:
	//	// адаптивный размер
	//{
	//	size_t i = left_count;
	//	float max_cell_size = 0;
	//	for (size_t j = 0; j * left_count + i - 1 < children_size; j++)
	//	{
	//		max_cell_size = std::max(max_cell_size, active_childrens[j * left_count + i - 1]->transform->GetWidth());
	//	}
	//	lefts.push_back(lefts[i - 1] + max_cell_size);
	//}
	//break;
	//}


	//// строки end
	//switch (rowSettings)
	//{
	//case ColumnGridLayoutGroup::CellSettings::FCAS:
	//	// адаптивный размер
	//{
	//	size_t i = top_count;
	//	float max_cell_size = 0;
	//	for (size_t j = 0; j < left_count && (i - 2) * left_count + j < children_size; j++)
	//	{
	//		max_cell_size = std::max(max_cell_size, active_childrens[(i - 2) * left_count + j]->transform->GetHeight());
	//	}
	//	tops.push_back(tops[i - 1] + max_cell_size * percents_row[i - 1]);
	//}
	//break;
	//case ColumnGridLayoutGroup::CellSettings::FCFS:
	//	// фикс размер
	//{
	//	size_t i = top_count;
	//	tops.push_back(tops[i - 1] + cell_size.y * percents_row[i - 1]);
	//}
	//break;
	//case ColumnGridLayoutGroup::CellSettings::ACFS:
	//	// фикс размер фдапт кол-во
	//{
	//	size_t i = top_count;
	//	tops.push_back(tops[i - 1] + cell_size.y);
	//}
	//break;
	//case ColumnGridLayoutGroup::CellSettings::ACAS:
	//	// адаптивный размер
	//{
	//	size_t i = top_count;
	//	float max_cell_size = 0;
	//	for (size_t j = 0; j < left_count && (i - 1) * left_count + j < children_size; j++)
	//	{
	//		max_cell_size = std::max(max_cell_size, active_childrens[(i - 1) * left_count + j]->transform->GetHeight());
	//	}
	//	tops.push_back(tops[i - 1] + max_cell_size);
	//}
	//break;
	//}


	Vector2 total_size{ lefts.back() - lefts.front() + cell_shift.x * (left_count - 1), tops.back() - tops.front() + cell_shift.y * (top_count - 1) };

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

		float
			shift_left = column * cell_shift.x,
			shift_top = row * cell_shift.y;

		float
			width = lefts[column + 1] - lefts[column],
			height = tops[row + 1] - tops[row];

		float
			left = lefts[column] + shift_left,
			top = tops[row] + shift_top;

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

void ColumnGridLayoutGroup::OnEditableChildren(IEventOnEditable::State stat)
{
	OnEditable(stat);
}

void ColumnGridLayoutGroup::upd()
{
	OnEditable(IEventOnEditable::State::Both);
}


void ColumnGridLayoutGroup::SetPersentRow(size_t i, float percent)
{
	percents_row.at(i) = percent;
	upd();
}
void ColumnGridLayoutGroup::SetPersentColumn(size_t i, float percent)
{
	percents_column.at(i) = percent;
	upd();
}

void ColumnGridLayoutGroup::SetCellSettings(CellSettings rows, CellSettings columns) {
	rowSettings = rows;
	columnSettings = columns;
	upd();
}
void ColumnGridLayoutGroup::SetRowSettings(CellSettings rs)
{
	rowSettings = rs;
	upd();
}
void ColumnGridLayoutGroup::SetColumnSettings(CellSettings cs)
{
	columnSettings = cs;
	upd();
}


void ColumnGridLayoutGroup::SetCellShift(Vector2 cs)
{
	cell_shift = cs;
	upd();
}

void ColumnGridLayoutGroup::SetWidthShift(float cs)
{
	cell_shift.x = cs;
	upd();
}

void ColumnGridLayoutGroup::SetHeightShift(float cs)
{
	cell_shift.y = cs;
	upd();
}

void ColumnGridLayoutGroup::SetCellCount(Vector2T<size_t> cc)
{
	cc.x = cc.x == 0 ? 1 : cc.x;
	cc.y = cc.y == 0 ? 1 : cc.y;
	cell_count = cc;
	if (percents_column.size() != cc.x) {
		percents_column.resize(cc.x, 1.f);
	}
	if (percents_row.size() != cc.y) {
		percents_row.resize(cc.y, 1.f);
	}
	upd();
}
void ColumnGridLayoutGroup::SetRowCount(size_t cc)
{
	cc = cc == 0 ? 1 : cc;
	cell_count.y = cc;
	if (percents_row.size() != cc) {
		percents_row.resize(cc, 1.f);
	}
	upd();
}
void ColumnGridLayoutGroup::SetColumnCount(size_t cc)
{
	cc = cc == 0 ? 1 : cc;
	cell_count.x = cc;
	if (percents_column.size() != cc) {
		percents_column.resize(cc, 1.f);
	}
	upd();
}