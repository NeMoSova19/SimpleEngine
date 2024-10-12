#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/IEventOnEditable.hpp>


void Transform::SetPosition(Vector2 const& p, Type type, Point across, Point parent_point)
{
    Vector2 d, D, NewPos, delta;
    switch (across)
    {
    case Transform::Point::LU:
        break;
    case Transform::Point::CU:
        d.x = size.x / 2;
        break;
    case Transform::Point::RU:
        d.x = size.x;
        break;
    case Transform::Point::LC:
        d.y = size.y / 2;
        break;
    case Transform::Point::CC:
        d.y = size.y / 2;
        d.x = size.x / 2;
        break;
    case Transform::Point::RC:
        d.y = size.y / 2;
        d.x = size.x;
        break;
    case Transform::Point::LD:
        d.y = size.y;
        break;
    case Transform::Point::CD:
        d.y = size.y;
        d.x = size.x / 2;
        break;
    case Transform::Point::RD:
        d = size;
        break;
    }

    if (type == Type::Local) {
        if (GetGameObject()->HasParent()) {
            D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition(parent_point);
        }
    }

    NewPos = D + p - d;

    delta = NewPos - pos;
    pos = NewPos;
    
    if (!delta.is_zero()) {
        ShiftPoses(delta);
        EditData data;
        data.state = EditData::Move;
        EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });
        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Move);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Move);
    }
}

void Transform::SetX(float x, Type type, Point across, Point parent_point)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };
    switch (across)
    {
    case Transform::Point::LU:
        break;
    case Transform::Point::CU:
        d = size.x / 2;
        break;
    case Transform::Point::RU:
        d = size.x;
        break;
    case Transform::Point::LC:
        break;
    case Transform::Point::CC:
        d = size.x / 2;
        break;
    case Transform::Point::RC:
        d = size.x;
        break;
    case Transform::Point::LD:
        break;
    case Transform::Point::CD:
        d = size.x / 2;
        break;
    case Transform::Point::RD:
        d = size.x;
        break;
    }

    if (type == Type::Local) {
        if (GetGameObject()->HasParent()) {
            D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition(parent_point).x;
        }
    }

    NewPos = D + x - d;

    delta = NewPos - pos.x;
    pos.x = NewPos;

    if (delta != 0){
        ShiftPoses({ delta, 0 });
        EditData data;
        data.state = EditData::Move;
        EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });

        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Move);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Move);
    }
}

void Transform::SetY(float y, Type type, Point across, Point parent_point)
{
    float d{ 0 }, D{ 0 }, NewPos{ 0 }, delta{ 0 };
    switch (across)
    {
    case Transform::Point::LU:
    case Transform::Point::CU:
    case Transform::Point::RU:
        break;
    case Transform::Point::LC:
        d = size.y / 2;
        break;
    case Transform::Point::CC:
        d = size.y / 2;
        break;
    case Transform::Point::RC:
        d = size.y / 2;
        break;
    case Transform::Point::LD:
        d = size.y;
        break;
    case Transform::Point::CD:
        d = size.y;
        break;
    case Transform::Point::RD:
        d = size.y;
        break;
    }

    if (type == Type::Local) {
        if (GetGameObject()->HasParent()) {
            D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition(parent_point).y;
        }
    }

    NewPos = D + y - d;

    delta = NewPos - pos.y;
    pos.y = NewPos;

    if (delta != 0){
        ShiftPoses({ 0, delta });
        EditData data;
        data.state = EditData::Move;
        EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });

        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Move);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Move);
    }
}

void Transform::SetLocalPosition(Vector2 const& p, Point your_point, Point parent_point)
{
    SetPosition(p, Type::Local, your_point, parent_point);
}

void Transform::SetLocalX(float x, Point across, Point parent_point)
{
    SetX(x, Type::Local, across, parent_point);
}

void Transform::SetLocalY(float y, Point across, Point parent_point)
{
    SetY(y, Type::Local, across, parent_point);
}

void Transform::SetGlobalPosition(Vector2 const& p, Point across)
{
    SetPosition(p, Type::Global, across);
}

void Transform::SetGlobalX(float x, Point across)
{
    SetX(x, Type::Global, across);
}

void Transform::SetGlobalY(float y, Point across)
{
    SetY(y, Type::Global, across);
}

void Transform::SetSize(Vector2 const& NewSize, Point across)
{
    Vector2 d;
    switch (across)
    {
    case Transform::Point::LU:
        d = {0, 0};
        break;
    case Transform::Point::CU:
        d = {size.x/2 - NewSize.x/2, 0};
        break;
    case Transform::Point::RU:
        d = {size.x - NewSize.x, 0};
        break;
    case Transform::Point::LC:
        d = {0, size.y/2 - NewSize.y/2};
        break;
    case Transform::Point::CC:
        d = size/2 - NewSize/2;
        break;
    case Transform::Point::RC:
        d = {size.x - NewSize.x, size.y/2 - NewSize.y/2};
        break;
    case Transform::Point::LD:
        d = {0, size.y - NewSize.y};
        break;
    case Transform::Point::CD:
        d = {size.x/2 - NewSize.x/2, size.y - NewSize.y};
        break;
    case Transform::Point::RD:
        d = size - NewSize;
        break;
    }

    Rect shift;
    shift.left = d.x;
    shift.top = d.y;
    shift.right = shift.left + NewSize.x - size.x;
    shift.bottom = shift.top + NewSize.y - size.y;

    size = NewSize;
    pos += d;

    if (shift.left || shift.top || shift.right || shift.bottom) {
        Shift(shift);
        EditData data;
        data.state = EditData::Both;
        EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });

        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Both);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Resize);
    }
}   

void Transform::SetWidth(float x, Point across)
{
    SetSize({ x, size.y }, across);
}

void Transform::SetHeight(float y, Point across)
{
    SetSize({ size.x, y }, across);
}

void Transform::SetAnchor(float x_min, float y_min, float x_max, float y_max)
{
    anchor.Minimum = {x_min, y_min};
    anchor.Maximum = {x_max, y_max};
}

void Transform::SetAnchorMin(float x, float y)
{
    anchor.Minimum = { x, y };
}

void Transform::SetAnchorMax(float x, float y)
{
    anchor.Maximum = {x, y};
}

void Transform::SetAnchorMinX(float x)
{
    anchor.Minimum.x = x;
}

void Transform::SetAnchorMinY(float y)
{
    anchor.Minimum.y = y;
}

void Transform::SetAnchorMaxX(float x)
{
    anchor.Maximum.x = x;
}

void Transform::SetAnchorMaxY(float y)
{
    anchor.Maximum.y = y;
}

void Transform::Move(Vector2 const& p)
{
    pos += p;
    if (!p.is_zero()) {
        ShiftPoses(p);
        EditData data;
        data.state = EditData::Move;
        EventController::Execute<ITransformEditableHandler>(gameObject.lock(), [data](auto comp) {comp->OnEditable(data); });

        //IEventOnEditable::CallOnEditable(gameObject.lock(), true, IEventOnEditable::State::Move);
        //IEventOnEditable::CallOnEditableChildren(gameObject.lock(), IEventOnEditable::State::Move);
    }
}

void Transform::MoveX(float x)
{
    Move({ x,0 });
}

void Transform::MoveY(float y)
{
    Move({ 0,y });
}

Vector2 Transform::GetPosition(Type type, Point across, Point parent_point)
{
    Vector2 d, D, k, p;
    switch (across)
    {
    case Transform::Point::LU:
        break;
    case Transform::Point::CU:
        d = { size.x / 2, 0 };
        break;
    case Transform::Point::RU:
        d = { size.x, 0 };
        break;
    case Transform::Point::LC:
        d = { 0, size.y / 2 };
        break;
    case Transform::Point::CC:
        d = { size.x / 2, size.y / 2 };
        break;
    case Transform::Point::RC:
        d = { size.x, size.y / 2 };
        break;
    case Transform::Point::LD:
        d = { 0, size.y };
        break;
    case Transform::Point::CD:
        d = { size.x / 2, size.y };
        break;
    case Transform::Point::RD:
        d = size;
        break;
    }

    if (type == Type::Local && GetGameObject()->HasParent()) {
        D = GetGameObject()->GetParent().lock()->transform->GetGlobalPosition(parent_point);
    }

    k = pos - D;
    p = k + d;

    return p;
}

float Transform::GetX(Type type, Point across, Point parent_point)
{
    float NewPos{ 0 };
    switch (across)
    {
    case Transform::Point::LU:
    case Transform::Point::LC:
    case Transform::Point::LD:
        NewPos = pos.x;
        break;
    case Transform::Point::CU:
    case Transform::Point::CC:
    case Transform::Point::CD:
        NewPos = pos.x + size.x / 2;
        break;
    case Transform::Point::RU:
    case Transform::Point::RC:
    case Transform::Point::RD:
        NewPos = pos.x + size.x;
        break;
    }
    if (type == Type::Local && GetGameObject()->HasParent()) NewPos -= GetGameObject()->GetParent().lock()->transform->GetGlobalX(parent_point);
    return NewPos;
}

float Transform::GetY(Type type, Point across, Point parent_point)
{
    float NewPos{ 0 };
    switch (across)
    {
    case Transform::Point::LU:
    case Transform::Point::CU:
    case Transform::Point::RU:
        NewPos = pos.y;
        break;
    case Transform::Point::LC:
    case Transform::Point::CC:
    case Transform::Point::RC:
        NewPos = pos.y + size.y / 2;
        break;
    case Transform::Point::LD:
    case Transform::Point::CD:
    case Transform::Point::RD:
        NewPos = pos.y + size.y;
        break;
    }
    if (type == Type::Local && GetGameObject()->HasParent()) NewPos -= GetGameObject()->GetParent().lock()->transform->GetGlobalY(parent_point);
    return NewPos;
}

Vector2 Transform::GetLocalPosition(Point across, Point parent_point)
{
    return GetPosition(Type::Local, across, parent_point);
}

float Transform::GetLocalX(Point across, Point parent_point)
{
    return GetX(Type::Local, across, parent_point);
}

float Transform::GetLocalY(Point across, Point parent_point)
{
    return GetY(Type::Local, across, parent_point);
}

Vector2 Transform::GetGlobalPosition(Point across)
{
    return GetPosition(Type::Global, across);
}

float Transform::GetGlobalX(Point across)
{
    return GetX(Type::Global, across);
}

float Transform::GetGlobalY(Point across)
{
    return GetY(Type::Global, across);
}


Vector2 Transform::GetSize()
{
    return size;
}

float Transform::GetWidth()
{
    return size.x;
}

float Transform::GetHeight()
{
    return size.y;
}

Vector2 Transform::GetAnchorMin() const
{
    return anchor.Minimum;
}

Vector2 Transform::GetAnchorMax() const
{
    return anchor.Maximum;
}

float Transform::GetAnchorMinX() const
{
    return anchor.Minimum.x;
}

float Transform::GetAnchorMinY() const
{
    return anchor.Minimum.y;
}

float Transform::GetAnchorMaxX() const
{
    return anchor.Maximum.x;
}

float Transform::GetAnchorMaxY() const
{
    return anchor.Maximum.y;
}

bool Transform::Contains(Vector2 const& p)
{
    Vector2 v = p - GetGlobalPosition(Point::LU);
    return v <= GetSize() && v >= Vector2(0, 0);
}

bool Transform::PopTransformUpdate()
{   
    if (!isTransformUpdated) return false;
    isTransformUpdated = false;
    return true;
}

void Transform::ShiftPoses(Vector2 d)
{
    for (auto i : GetGameObject()->GetChildren()) {
        ShiftPoses(i->transform, d);
    }
    isTransformUpdated = true;
}

void Transform::ShiftPoses(std::shared_ptr<Transform> t, Vector2 d)
{
    if (d.is_zero()) return;
    t->pos += d;
    for (auto i : t->GetGameObject()->GetChildren()) {
        ShiftPoses(i->transform, d);
    }
}

void Transform::Shift(Rect r)
{
    for (auto i : GetGameObject()->GetChildren()) {
        Shift(i->transform, r);
    }
    isTransformUpdated = true;
}

void Transform::Shift(std::shared_ptr<Transform> t, Rect r)
{
    if (r.IsZero()) return;

    Vector2 size { r.Minus().MultiplyTermWise(t->anchor.Minus()) };
    
    r.left  *= 1 - t->anchor.Minimum.x;
    r.top   *= 1 - t->anchor.Minimum.y;
    r.right *= t->anchor.Minimum.x;
    r.bottom *= t->anchor.Minimum.y;
    Vector2 delta = {r.left+r.right, r.top+r.bottom};

    t->size += size; 
    t->pos += delta;

    for (auto i : t->GetGameObject()->GetChildren()) {
        Shift(i->transform, { delta, delta + size });
    }
}

BasicClass* Anchor::New() { return new Anchor(); }      
BasicClass* Anchor::Copy() { return new Anchor(*this); }

std::string Anchor::GetName() { return "Anchor"; }
size_t Anchor::GetHash() { return typeid(Anchor).hash_code(); }

void Anchor::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		Minimum = Vector2(0.5F, 0.5F);
		Maximum = Vector2(0.5F, 0.5F);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "Minimum", [&]() { Minimum = Vector2(0.5F, 0.5F); }},
		{ "Maximum", [&]() { Maximum = Vector2(0.5F, 0.5F); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Anchor::GetFields()
{
    return 
	{
		{ "Minimum", SVariable(Minimum)},
		{ "Maximum", SVariable(Maximum)},

    };
}
SVariable Anchor::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "Minimum", [&]() { return SVariable(Minimum); }},
		{ "Maximum", [&]() { return SVariable(Maximum); }},

    } [name] ();
}

std::vector<std::string> const& Anchor::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"Minimum",
		"Maximum",

    };
    return v;
}

bool Anchor::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "Minimum", 
		 "Maximum", 
  
    };
    return v.contains(name);
}



Json Anchor::Serialize()
{
    return "";
}

void Anchor::Deserialize(Json const& json)
{
}

Anchor::_::_() {
    Bridge::componentTable[typeid(Anchor).hash_code()].name = "Anchor";
    Bridge::componentTable[typeid(Anchor).hash_code()].variables = 
    {
		 "Minimum", 
		 "Maximum", 
  
    };
    Bridge::componentTable[typeid(Anchor).hash_code()].get = []() { return std::make_shared<Anchor>(); };
}
Anchor::_::~_() {
    Bridge::componentTable.erase(typeid(Anchor).hash_code());
}


BasicClass* Rect::New() { return new Rect(); }      
BasicClass* Rect::Copy() { return new Rect(*this); }

std::string Rect::GetName() { return "Rect"; }
size_t Rect::GetHash() { return typeid(Rect).hash_code(); }

void Rect::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		left = float(0);
		top = float(0);
		right = float(0);
		bottom = float(0);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "left", [&]() { left = float(0); }},
		{ "top", [&]() { top = float(0); }},
		{ "right", [&]() { right = float(0); }},
		{ "bottom", [&]() { bottom = float(0); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Rect::GetFields()
{
    return 
	{
		{ "left", SVariable(left)},
		{ "top", SVariable(top)},
		{ "right", SVariable(right)},
		{ "bottom", SVariable(bottom)},

    };
}
SVariable Rect::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "left", [&]() { return SVariable(left); }},
		{ "top", [&]() { return SVariable(top); }},
		{ "right", [&]() { return SVariable(right); }},
		{ "bottom", [&]() { return SVariable(bottom); }},

    } [name] ();
}

std::vector<std::string> const& Rect::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"left",
		"top",
		"right",
		"bottom",

    };
    return v;
}

bool Rect::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "left", 
		 "top", 
		 "right", 
		 "bottom", 
  
    };
    return v.contains(name);
}



Json Rect::Serialize()
{
    return "";
}

void Rect::Deserialize(Json const& json)
{
}

Rect::_::_() {
    Bridge::componentTable[typeid(Rect).hash_code()].name = "Rect";
    Bridge::componentTable[typeid(Rect).hash_code()].variables = 
    {
		 "left", 
		 "top", 
		 "right", 
		 "bottom", 
  
    };
    Bridge::componentTable[typeid(Rect).hash_code()].get = []() { return std::make_shared<Rect>(); };
}
Rect::_::~_() {
    Bridge::componentTable.erase(typeid(Rect).hash_code());
}


BasicClass* Transform::New() { return new Transform(); }      
BasicClass* Transform::Copy() { return new Transform(*this); }

std::string Transform::GetName() { return "Transform"; }
size_t Transform::GetHash() { return typeid(Transform).hash_code(); }

void Transform::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		
		
		pos = Vector2();
		size = Vector2();
		anchor = Anchor();

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "IsActive", [&]() {  }},
		{ "gameObject", [&]() {  }},
		{ "pos", [&]() { pos = Vector2(); }},
		{ "size", [&]() { size = Vector2(); }},
		{ "anchor", [&]() { anchor = Anchor(); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Transform::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "pos", SVariable(pos)},
		{ "size", SVariable(size)},
		{ "anchor", SVariable(anchor)},

    };
}
SVariable Transform::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "pos", [&]() { return SVariable(pos); }},
		{ "size", [&]() { return SVariable(size); }},
		{ "anchor", [&]() { return SVariable(anchor); }},

    } [name] ();
}

std::vector<std::string> const& Transform::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"pos",
		"size",
		"anchor",

    };
    return v;
}

bool Transform::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "pos", 
		 "size", 
		 "anchor", 
  
    };
    return v.contains(name);
}



Json Transform::Serialize()
{
    return "";
}

void Transform::Deserialize(Json const& json)
{
}

Transform::_::_() {
    Bridge::componentTable[typeid(Transform).hash_code()].name = "Transform";
    Bridge::componentTable[typeid(Transform).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "pos", 
		 "size", 
		 "anchor", 
  
    };
    Bridge::componentTable[typeid(Transform).hash_code()].get = []() { return std::make_shared<Transform>(); };
}
Transform::_::~_() {
    Bridge::componentTable.erase(typeid(Transform).hash_code());
}

static inline struct __EnumInfoBase_Transform__Point
{
	__EnumInfoBase_Transform__Point()
	{
		Bridge::enumTable[typeid(Transform::Point).hash_code()].name = "Transform__Point";
		Bridge::enumTable[typeid(Transform::Point).hash_code()].GetKeyValueMap =
		{
			{(size_t)Transform::Point::LU, "LU"},
			{(size_t)Transform::Point::CU, "CU"},
			{(size_t)Transform::Point::RU, "RU"},
			{(size_t)Transform::Point::LC, "LC"},
			{(size_t)Transform::Point::CC, "CC"},
			{(size_t)Transform::Point::RC, "RC"},
			{(size_t)Transform::Point::LD, "LD"},
			{(size_t)Transform::Point::CD, "CD"},
			{(size_t)Transform::Point::RD, "RD"},
		};
		Bridge::enumTable[typeid(Transform::Point).hash_code()].GetValueKeyMap =
		{
			{"LU", (size_t)Transform::Point::LU}, 
			{"CU", (size_t)Transform::Point::CU}, 
			{"RU", (size_t)Transform::Point::RU}, 
			{"LC", (size_t)Transform::Point::LC}, 
			{"CC", (size_t)Transform::Point::CC}, 
			{"RC", (size_t)Transform::Point::RC}, 
			{"LD", (size_t)Transform::Point::LD}, 
			{"CD", (size_t)Transform::Point::CD}, 
			{"RD", (size_t)Transform::Point::RD}, 
       };
	}
	~__EnumInfoBase_Transform__Point()
	{
		Bridge::enumTable.erase(typeid(Transform::Point).hash_code());
	}
} __enumInfoBase_Transform__Point;

static inline struct __EnumInfoBase_Transform__Type
{
	__EnumInfoBase_Transform__Type()
	{
		Bridge::enumTable[typeid(Transform::Type).hash_code()].name = "Transform__Type";
		Bridge::enumTable[typeid(Transform::Type).hash_code()].GetKeyValueMap =
		{
			{(size_t)Transform::Type::Local, "Local"},
			{(size_t)Transform::Type::Global, "Global"},
		};
		Bridge::enumTable[typeid(Transform::Type).hash_code()].GetValueKeyMap =
		{
			{"Local", (size_t)Transform::Type::Local}, 
			{"Global", (size_t)Transform::Type::Global}, 
       };
	}
	~__EnumInfoBase_Transform__Type()
	{
		Bridge::enumTable.erase(typeid(Transform::Type).hash_code());
	}
} __enumInfoBase_Transform__Type;
