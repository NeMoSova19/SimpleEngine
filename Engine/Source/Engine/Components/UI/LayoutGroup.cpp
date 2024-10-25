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


static inline struct __EnumInfoBase_ColumnGridLayoutGroup__CellSettings
{
	__EnumInfoBase_ColumnGridLayoutGroup__CellSettings()
	{
		Bridge::enumTable[typeid(ColumnGridLayoutGroup::CellSettings).hash_code()].name = "ColumnGridLayoutGroup__CellSettings";
		Bridge::enumTable[typeid(ColumnGridLayoutGroup::CellSettings).hash_code()].GetKeyValueMap =
		{
			{(size_t)ColumnGridLayoutGroup::CellSettings::FCFS, "FCFS"},
			{(size_t)ColumnGridLayoutGroup::CellSettings::FCAS, "FCAS"},
			{(size_t)ColumnGridLayoutGroup::CellSettings::ACFS, "ACFS"},
		};
		Bridge::enumTable[typeid(ColumnGridLayoutGroup::CellSettings).hash_code()].GetValueKeyMap =
		{
			{"FCFS", (size_t)ColumnGridLayoutGroup::CellSettings::FCFS}, 
			{"FCAS", (size_t)ColumnGridLayoutGroup::CellSettings::FCAS}, 
			{"ACFS", (size_t)ColumnGridLayoutGroup::CellSettings::ACFS}, 
       };
	}
	~__EnumInfoBase_ColumnGridLayoutGroup__CellSettings()
	{
		Bridge::enumTable.erase(typeid(ColumnGridLayoutGroup::CellSettings).hash_code());
	}
} __enumInfoBase_ColumnGridLayoutGroup__CellSettings;

static inline struct __EnumInfoBase_HorizontalLayoutGroup__CellSettings
{
	__EnumInfoBase_HorizontalLayoutGroup__CellSettings()
	{
		Bridge::enumTable[typeid(HorizontalLayoutGroup::CellSettings).hash_code()].name = "HorizontalLayoutGroup__CellSettings";
		Bridge::enumTable[typeid(HorizontalLayoutGroup::CellSettings).hash_code()].GetKeyValueMap =
		{
			{(size_t)HorizontalLayoutGroup::CellSettings::FCFS, "FCFS"},
			{(size_t)HorizontalLayoutGroup::CellSettings::FCAS, "FCAS"},
			{(size_t)HorizontalLayoutGroup::CellSettings::ACFS, "ACFS"},
			{(size_t)HorizontalLayoutGroup::CellSettings::ACAS, "ACAS"},
		};
		Bridge::enumTable[typeid(HorizontalLayoutGroup::CellSettings).hash_code()].GetValueKeyMap =
		{
			{"FCFS", (size_t)HorizontalLayoutGroup::CellSettings::FCFS}, 
			{"FCAS", (size_t)HorizontalLayoutGroup::CellSettings::FCAS}, 
			{"ACFS", (size_t)HorizontalLayoutGroup::CellSettings::ACFS}, 
			{"ACAS", (size_t)HorizontalLayoutGroup::CellSettings::ACAS}, 
       };
	}
	~__EnumInfoBase_HorizontalLayoutGroup__CellSettings()
	{
		Bridge::enumTable.erase(typeid(HorizontalLayoutGroup::CellSettings).hash_code());
	}
} __enumInfoBase_HorizontalLayoutGroup__CellSettings;

static inline struct __EnumInfoBase_VerticalLayoutGroup__CellSettings
{
	__EnumInfoBase_VerticalLayoutGroup__CellSettings()
	{
		Bridge::enumTable[typeid(VerticalLayoutGroup::CellSettings).hash_code()].name = "VerticalLayoutGroup__CellSettings";
		Bridge::enumTable[typeid(VerticalLayoutGroup::CellSettings).hash_code()].GetKeyValueMap =
		{
			{(size_t)VerticalLayoutGroup::CellSettings::FCFS, "FCFS"},
			{(size_t)VerticalLayoutGroup::CellSettings::FCAS, "FCAS"},
			{(size_t)VerticalLayoutGroup::CellSettings::ACFS, "ACFS"},
			{(size_t)VerticalLayoutGroup::CellSettings::ACAS, "ACAS"},
		};
		Bridge::enumTable[typeid(VerticalLayoutGroup::CellSettings).hash_code()].GetValueKeyMap =
		{
			{"FCFS", (size_t)VerticalLayoutGroup::CellSettings::FCFS}, 
			{"FCAS", (size_t)VerticalLayoutGroup::CellSettings::FCAS}, 
			{"ACFS", (size_t)VerticalLayoutGroup::CellSettings::ACFS}, 
			{"ACAS", (size_t)VerticalLayoutGroup::CellSettings::ACAS}, 
       };
	}
	~__EnumInfoBase_VerticalLayoutGroup__CellSettings()
	{
		Bridge::enumTable.erase(typeid(VerticalLayoutGroup::CellSettings).hash_code());
	}
} __enumInfoBase_VerticalLayoutGroup__CellSettings;
