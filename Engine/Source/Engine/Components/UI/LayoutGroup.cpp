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


BasicClass* ColumnGridLayoutGroup::New() { return new ColumnGridLayoutGroup(); }      
BasicClass* ColumnGridLayoutGroup::Copy() { return new ColumnGridLayoutGroup(*this); }

std::string ColumnGridLayoutGroup::GetName() { return "ColumnGridLayoutGroup"; }
size_t ColumnGridLayoutGroup::GetHash() { return typeid(ColumnGridLayoutGroup).hash_code(); }

void ColumnGridLayoutGroup::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		alignment = Transform::Point(Transform::Point::CC);
		total_alignment = Transform::Point(Transform::Point::CC);
		control_childrens = bool(false);
		adaptive_width = bool(false);
		adaptive_height = bool(false);
		cell_size = Vector2(50, 50);
		IsActive = bool(true);
		gameObject = nullptr;
		percents_row = std::vector<float>(1.F);
		percents_column = std::vector<float>(1.F);
		rowSettings = CellSettings(CellSettings::ACFS);
		columnSettings = CellSettings(CellSettings::FCFS);
		cell_shift = Vector2(0, 0);
		cell_count = Vector2T<size_t>(1, 1);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "alignment", [&]() { alignment = Transform::Point(Transform::Point::CC); }},
		{ "total_alignment", [&]() { total_alignment = Transform::Point(Transform::Point::CC); }},
		{ "control_childrens", [&]() { control_childrens = bool(false); }},
		{ "adaptive_width", [&]() { adaptive_width = bool(false); }},
		{ "adaptive_height", [&]() { adaptive_height = bool(false); }},
		{ "cell_size", [&]() { cell_size = Vector2(50, 50); }},
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},
		{ "percents_row", [&]() { percents_row = std::vector<float>(1.F); }},
		{ "percents_column", [&]() { percents_column = std::vector<float>(1.F); }},
		{ "rowSettings", [&]() { rowSettings = CellSettings(CellSettings::ACFS); }},
		{ "columnSettings", [&]() { columnSettings = CellSettings(CellSettings::FCFS); }},
		{ "cell_shift", [&]() { cell_shift = Vector2(0, 0); }},
		{ "cell_count", [&]() { cell_count = Vector2T<size_t>(1, 1); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> ColumnGridLayoutGroup::GetFields()
{
    return 
	{
		{ "alignment", SVariable(alignment)},
		{ "total_alignment", SVariable(total_alignment)},
		{ "control_childrens", SVariable(control_childrens)},
		{ "adaptive_width", SVariable(adaptive_width)},
		{ "adaptive_height", SVariable(adaptive_height)},
		{ "cell_size", SVariable(cell_size)},
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "percents_row", SVariable(percents_row)},
		{ "percents_column", SVariable(percents_column)},
		{ "rowSettings", SVariable(rowSettings)},
		{ "columnSettings", SVariable(columnSettings)},
		{ "cell_shift", SVariable(cell_shift)},
		{ "cell_count", SVariable(cell_count)},

    };
}
SVariable ColumnGridLayoutGroup::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "alignment", [&]() { return SVariable(alignment); }},
		{ "total_alignment", [&]() { return SVariable(total_alignment); }},
		{ "control_childrens", [&]() { return SVariable(control_childrens); }},
		{ "adaptive_width", [&]() { return SVariable(adaptive_width); }},
		{ "adaptive_height", [&]() { return SVariable(adaptive_height); }},
		{ "cell_size", [&]() { return SVariable(cell_size); }},
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "percents_row", [&]() { return SVariable(percents_row); }},
		{ "percents_column", [&]() { return SVariable(percents_column); }},
		{ "rowSettings", [&]() { return SVariable(rowSettings); }},
		{ "columnSettings", [&]() { return SVariable(columnSettings); }},
		{ "cell_shift", [&]() { return SVariable(cell_shift); }},
		{ "cell_count", [&]() { return SVariable(cell_count); }},

    } [name] ();
}

std::vector<std::string> const& ColumnGridLayoutGroup::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"alignment",
		"total_alignment",
		"control_childrens",
		"adaptive_width",
		"adaptive_height",
		"cell_size",
		"IsActive",
		"gameObject",
		"percents_row",
		"percents_column",
		"rowSettings",
		"columnSettings",
		"cell_shift",
		"cell_count",

    };
    return v;
}

bool ColumnGridLayoutGroup::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "alignment", 
		 "total_alignment", 
		 "control_childrens", 
		 "adaptive_width", 
		 "adaptive_height", 
		 "cell_size", 
		 "IsActive", 
		 "gameObject", 
		 "percents_row", 
		 "percents_column", 
		 "rowSettings", 
		 "columnSettings", 
		 "cell_shift", 
		 "cell_count", 
  
    };
    return v.contains(name);
}



Json ColumnGridLayoutGroup::Serialize()
{
    return "";
}

void ColumnGridLayoutGroup::Deserialize(Json const& json)
{
}

ColumnGridLayoutGroup::_::_() {
    Bridge::componentTable[typeid(ColumnGridLayoutGroup).hash_code()].name = "ColumnGridLayoutGroup";
    Bridge::componentTable[typeid(ColumnGridLayoutGroup).hash_code()].variables = 
    {
		 "alignment", 
		 "total_alignment", 
		 "control_childrens", 
		 "adaptive_width", 
		 "adaptive_height", 
		 "cell_size", 
		 "IsActive", 
		 "gameObject", 
		 "percents_row", 
		 "percents_column", 
		 "rowSettings", 
		 "columnSettings", 
		 "cell_shift", 
		 "cell_count", 
  
    };
    Bridge::componentTable[typeid(ColumnGridLayoutGroup).hash_code()].get = []() { return std::make_shared<ColumnGridLayoutGroup>(); };
}
ColumnGridLayoutGroup::_::~_() {
    Bridge::componentTable.erase(typeid(ColumnGridLayoutGroup).hash_code());
}


BasicClass* HorizontalLayoutGroup::New() { return new HorizontalLayoutGroup(); }      
BasicClass* HorizontalLayoutGroup::Copy() { return new HorizontalLayoutGroup(*this); }

std::string HorizontalLayoutGroup::GetName() { return "HorizontalLayoutGroup"; }
size_t HorizontalLayoutGroup::GetHash() { return typeid(HorizontalLayoutGroup).hash_code(); }

void HorizontalLayoutGroup::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		alignment = Transform::Point(Transform::Point::CC);
		total_alignment = Transform::Point(Transform::Point::CC);
		control_childrens = bool(false);
		adaptive_width = bool(false);
		adaptive_height = bool(false);
		cell_size = Vector2(50, 50);
		IsActive = bool(true);
		gameObject = nullptr;
		percents = std::vector<float>(1.F);
		settings = CellSettings(CellSettings::ACFS);
		cell_shift = float(0);
		cell_count = size_t(1);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "alignment", [&]() { alignment = Transform::Point(Transform::Point::CC); }},
		{ "total_alignment", [&]() { total_alignment = Transform::Point(Transform::Point::CC); }},
		{ "control_childrens", [&]() { control_childrens = bool(false); }},
		{ "adaptive_width", [&]() { adaptive_width = bool(false); }},
		{ "adaptive_height", [&]() { adaptive_height = bool(false); }},
		{ "cell_size", [&]() { cell_size = Vector2(50, 50); }},
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},
		{ "percents", [&]() { percents = std::vector<float>(1.F); }},
		{ "settings", [&]() { settings = CellSettings(CellSettings::ACFS); }},
		{ "cell_shift", [&]() { cell_shift = float(0); }},
		{ "cell_count", [&]() { cell_count = size_t(1); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> HorizontalLayoutGroup::GetFields()
{
    return 
	{
		{ "alignment", SVariable(alignment)},
		{ "total_alignment", SVariable(total_alignment)},
		{ "control_childrens", SVariable(control_childrens)},
		{ "adaptive_width", SVariable(adaptive_width)},
		{ "adaptive_height", SVariable(adaptive_height)},
		{ "cell_size", SVariable(cell_size)},
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "percents", SVariable(percents)},
		{ "settings", SVariable(settings)},
		{ "cell_shift", SVariable(cell_shift)},
		{ "cell_count", SVariable(cell_count)},

    };
}
SVariable HorizontalLayoutGroup::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "alignment", [&]() { return SVariable(alignment); }},
		{ "total_alignment", [&]() { return SVariable(total_alignment); }},
		{ "control_childrens", [&]() { return SVariable(control_childrens); }},
		{ "adaptive_width", [&]() { return SVariable(adaptive_width); }},
		{ "adaptive_height", [&]() { return SVariable(adaptive_height); }},
		{ "cell_size", [&]() { return SVariable(cell_size); }},
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "percents", [&]() { return SVariable(percents); }},
		{ "settings", [&]() { return SVariable(settings); }},
		{ "cell_shift", [&]() { return SVariable(cell_shift); }},
		{ "cell_count", [&]() { return SVariable(cell_count); }},

    } [name] ();
}

std::vector<std::string> const& HorizontalLayoutGroup::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"alignment",
		"total_alignment",
		"control_childrens",
		"adaptive_width",
		"adaptive_height",
		"cell_size",
		"IsActive",
		"gameObject",
		"percents",
		"settings",
		"cell_shift",
		"cell_count",

    };
    return v;
}

bool HorizontalLayoutGroup::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "alignment", 
		 "total_alignment", 
		 "control_childrens", 
		 "adaptive_width", 
		 "adaptive_height", 
		 "cell_size", 
		 "IsActive", 
		 "gameObject", 
		 "percents", 
		 "settings", 
		 "cell_shift", 
		 "cell_count", 
  
    };
    return v.contains(name);
}



Json HorizontalLayoutGroup::Serialize()
{
    return "";
}

void HorizontalLayoutGroup::Deserialize(Json const& json)
{
}

HorizontalLayoutGroup::_::_() {
    Bridge::componentTable[typeid(HorizontalLayoutGroup).hash_code()].name = "HorizontalLayoutGroup";
    Bridge::componentTable[typeid(HorizontalLayoutGroup).hash_code()].variables = 
    {
		 "alignment", 
		 "total_alignment", 
		 "control_childrens", 
		 "adaptive_width", 
		 "adaptive_height", 
		 "cell_size", 
		 "IsActive", 
		 "gameObject", 
		 "percents", 
		 "settings", 
		 "cell_shift", 
		 "cell_count", 
  
    };
    Bridge::componentTable[typeid(HorizontalLayoutGroup).hash_code()].get = []() { return std::make_shared<HorizontalLayoutGroup>(); };
}
HorizontalLayoutGroup::_::~_() {
    Bridge::componentTable.erase(typeid(HorizontalLayoutGroup).hash_code());
}


BasicClass* LayoutGroup::New() { return nullptr; }      
BasicClass* LayoutGroup::Copy() { return nullptr; }

std::string LayoutGroup::GetName() { return "LayoutGroup"; }
size_t LayoutGroup::GetHash() { return typeid(LayoutGroup).hash_code(); }

void LayoutGroup::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		alignment = Transform::Point(Transform::Point::CC);
		total_alignment = Transform::Point(Transform::Point::CC);
		control_childrens = bool(false);
		adaptive_width = bool(false);
		adaptive_height = bool(false);
		cell_size = Vector2(50, 50);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "alignment", [&]() { alignment = Transform::Point(Transform::Point::CC); }},
		{ "total_alignment", [&]() { total_alignment = Transform::Point(Transform::Point::CC); }},
		{ "control_childrens", [&]() { control_childrens = bool(false); }},
		{ "adaptive_width", [&]() { adaptive_width = bool(false); }},
		{ "adaptive_height", [&]() { adaptive_height = bool(false); }},
		{ "cell_size", [&]() { cell_size = Vector2(50, 50); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> LayoutGroup::GetFields()
{
    return 
	{
		{ "alignment", SVariable(alignment)},
		{ "total_alignment", SVariable(total_alignment)},
		{ "control_childrens", SVariable(control_childrens)},
		{ "adaptive_width", SVariable(adaptive_width)},
		{ "adaptive_height", SVariable(adaptive_height)},
		{ "cell_size", SVariable(cell_size)},

    };
}
SVariable LayoutGroup::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "alignment", [&]() { return SVariable(alignment); }},
		{ "total_alignment", [&]() { return SVariable(total_alignment); }},
		{ "control_childrens", [&]() { return SVariable(control_childrens); }},
		{ "adaptive_width", [&]() { return SVariable(adaptive_width); }},
		{ "adaptive_height", [&]() { return SVariable(adaptive_height); }},
		{ "cell_size", [&]() { return SVariable(cell_size); }},

    } [name] ();
}

std::vector<std::string> const& LayoutGroup::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"alignment",
		"total_alignment",
		"control_childrens",
		"adaptive_width",
		"adaptive_height",
		"cell_size",

    };
    return v;
}

bool LayoutGroup::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "alignment", 
		 "total_alignment", 
		 "control_childrens", 
		 "adaptive_width", 
		 "adaptive_height", 
		 "cell_size", 
  
    };
    return v.contains(name);
}



Json LayoutGroup::Serialize()
{
    return "";
}

void LayoutGroup::Deserialize(Json const& json)
{
}

LayoutGroup::_::_() {
    Bridge::componentTable[typeid(LayoutGroup).hash_code()].name = "LayoutGroup";
    Bridge::componentTable[typeid(LayoutGroup).hash_code()].variables = 
    {
		 "alignment", 
		 "total_alignment", 
		 "control_childrens", 
		 "adaptive_width", 
		 "adaptive_height", 
		 "cell_size", 
  
    };
    Bridge::componentTable[typeid(LayoutGroup).hash_code()].get = []() { return std::make_shared<VerticalLayoutGroup>(); };
}
LayoutGroup::_::~_() {
    Bridge::componentTable.erase(typeid(LayoutGroup).hash_code());
}


BasicClass* VerticalLayoutGroup::New() { return new VerticalLayoutGroup(); }      
BasicClass* VerticalLayoutGroup::Copy() { return new VerticalLayoutGroup(*this); }

std::string VerticalLayoutGroup::GetName() { return "VerticalLayoutGroup"; }
size_t VerticalLayoutGroup::GetHash() { return typeid(VerticalLayoutGroup).hash_code(); }

void VerticalLayoutGroup::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		alignment = Transform::Point(Transform::Point::CC);
		total_alignment = Transform::Point(Transform::Point::CC);
		control_childrens = bool(false);
		adaptive_width = bool(false);
		adaptive_height = bool(false);
		cell_size = Vector2(50, 50);
		IsActive = bool(true);
		gameObject = nullptr;
		percents = std::vector<float>(1.F);
		settings = CellSettings(CellSettings::ACFS);
		cell_shift = float(0);
		cell_count = size_t(1);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "alignment", [&]() { alignment = Transform::Point(Transform::Point::CC); }},
		{ "total_alignment", [&]() { total_alignment = Transform::Point(Transform::Point::CC); }},
		{ "control_childrens", [&]() { control_childrens = bool(false); }},
		{ "adaptive_width", [&]() { adaptive_width = bool(false); }},
		{ "adaptive_height", [&]() { adaptive_height = bool(false); }},
		{ "cell_size", [&]() { cell_size = Vector2(50, 50); }},
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},
		{ "percents", [&]() { percents = std::vector<float>(1.F); }},
		{ "settings", [&]() { settings = CellSettings(CellSettings::ACFS); }},
		{ "cell_shift", [&]() { cell_shift = float(0); }},
		{ "cell_count", [&]() { cell_count = size_t(1); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> VerticalLayoutGroup::GetFields()
{
    return 
	{
		{ "alignment", SVariable(alignment)},
		{ "total_alignment", SVariable(total_alignment)},
		{ "control_childrens", SVariable(control_childrens)},
		{ "adaptive_width", SVariable(adaptive_width)},
		{ "adaptive_height", SVariable(adaptive_height)},
		{ "cell_size", SVariable(cell_size)},
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "percents", SVariable(percents)},
		{ "settings", SVariable(settings)},
		{ "cell_shift", SVariable(cell_shift)},
		{ "cell_count", SVariable(cell_count)},

    };
}
SVariable VerticalLayoutGroup::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "alignment", [&]() { return SVariable(alignment); }},
		{ "total_alignment", [&]() { return SVariable(total_alignment); }},
		{ "control_childrens", [&]() { return SVariable(control_childrens); }},
		{ "adaptive_width", [&]() { return SVariable(adaptive_width); }},
		{ "adaptive_height", [&]() { return SVariable(adaptive_height); }},
		{ "cell_size", [&]() { return SVariable(cell_size); }},
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "percents", [&]() { return SVariable(percents); }},
		{ "settings", [&]() { return SVariable(settings); }},
		{ "cell_shift", [&]() { return SVariable(cell_shift); }},
		{ "cell_count", [&]() { return SVariable(cell_count); }},

    } [name] ();
}

std::vector<std::string> const& VerticalLayoutGroup::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"alignment",
		"total_alignment",
		"control_childrens",
		"adaptive_width",
		"adaptive_height",
		"cell_size",
		"IsActive",
		"gameObject",
		"percents",
		"settings",
		"cell_shift",
		"cell_count",

    };
    return v;
}

bool VerticalLayoutGroup::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "alignment", 
		 "total_alignment", 
		 "control_childrens", 
		 "adaptive_width", 
		 "adaptive_height", 
		 "cell_size", 
		 "IsActive", 
		 "gameObject", 
		 "percents", 
		 "settings", 
		 "cell_shift", 
		 "cell_count", 
  
    };
    return v.contains(name);
}



Json VerticalLayoutGroup::Serialize()
{
    return "";
}

void VerticalLayoutGroup::Deserialize(Json const& json)
{
}

VerticalLayoutGroup::_::_() {
    Bridge::componentTable[typeid(VerticalLayoutGroup).hash_code()].name = "VerticalLayoutGroup";
    Bridge::componentTable[typeid(VerticalLayoutGroup).hash_code()].variables = 
    {
		 "alignment", 
		 "total_alignment", 
		 "control_childrens", 
		 "adaptive_width", 
		 "adaptive_height", 
		 "cell_size", 
		 "IsActive", 
		 "gameObject", 
		 "percents", 
		 "settings", 
		 "cell_shift", 
		 "cell_count", 
  
    };
    Bridge::componentTable[typeid(VerticalLayoutGroup).hash_code()].get = []() { return std::make_shared<VerticalLayoutGroup>(); };
}
VerticalLayoutGroup::_::~_() {
    Bridge::componentTable.erase(typeid(VerticalLayoutGroup).hash_code());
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
