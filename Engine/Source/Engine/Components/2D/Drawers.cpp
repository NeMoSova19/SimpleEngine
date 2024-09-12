#include <Engine/System/ResourceManager.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/System/Time.hpp>

void Image::OnCreate()
{
	var[0].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::LU);
	var[1].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::RU);
	var[2].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::RD);
	var[3].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::LD);
}

void Image::OnEditable(IEventOnEditable::State state)
{
	var[0].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::LU);
	var[1].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::RU);
	var[2].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::RD);
	var[3].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::LD);
}

void Image::OnDraw()
{
	var[0].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::LU);
	var[1].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::RU);
	var[2].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::RD);
	var[3].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::LD);
	Windower::Draw(var, rs);
}

void Image::SetImage(std::string path)
{
	//GameObject::NeedDraw = true;
    if (path == this->image_path) return;
    this->image_path = path;
	
	if (path.empty()) {
		this->rs.texture = nullptr;
		return;
	}
	
    this->rs.texture = &ResourceManager::GetTexture(path);
	auto s = this->rs.texture->getSize();
	this->var[0].texCoords = { 0, 0 };
	this->var[1].texCoords = { (float)s.x, 0 };
	this->var[2].texCoords = { (float)s.x, (float)s.y };
	this->var[3].texCoords = { 0, (float)s.y };
}

void Image::SetColor(RGBA color)
{
	///GameObject::NeedDraw = true;
    if (RGBA::RGBA_equals(this->col, color)) return;
    this->col = color;
	var[0].color = col;
	var[1].color = col;
	var[2].color = col;
	var[3].color = col;
}

void Image::SetVertexColor(size_t n, RGBA color)
{
	var[n].color = color;
	this->col = RGBA::White;
	for (size_t i = 0; i < 4; i++)
	{
		this->col *= var[i].color;
	}
}

void Image::SetImageRect(Vector2 top_left, Vector2 size)
{
	//GameObject::NeedDraw = true;
	this->var[0].texCoords = { top_left.x         , top_left.y          };
	this->var[1].texCoords = { top_left.x + size.x, top_left.y          };
	this->var[2].texCoords = { top_left.x + size.x, top_left.y + size.y };
	this->var[3].texCoords = { top_left.x         , top_left.y + size.y };
}

void Image::ResetImageRect()
{
	//GameObject::NeedDraw = true;
	auto s = this->rs.texture->getSize();
	this->var[0].texCoords = { 0, 0 };
	this->var[1].texCoords = { (float)s.x, 0 };
	this->var[2].texCoords = { (float)s.x, (float)s.y };
	this->var[3].texCoords = { 0, (float)s.y };
}

std::string Image::GetImage()
{
    return image_path;
}

RGBA Image::GetColor()
{
    return col;
}

Vector2 Image::GetImageSize()
{
	return this->rs.texture->getSize();
}





void Sprite::OnEditable(IEventOnEditable::State state)
{
	var[0].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::LU);
	var[1].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::RU);
	var[2].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::RD);
	var[3].position = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::LD);
}

void Sprite::OnDraw()
{
	if (anim_time != 0) {
		total_anim_time += Time::GetElapsedTime();
		if (total_anim_time >= anim_time) {
			total_anim_time -= anim_time;
			NextNumber();
		}
	}
	Windower::Draw(var, rs);
}

void Sprite::SetColor(RGBA color)
{
	//GameObject::NeedDraw = true;
	if (RGBA::RGBA_equals(this->col, color)) return;
	this->col = color;
	var[0].color = col;
	var[1].color = col;
	var[2].color = col;
	var[3].color = col;
}

void Sprite::SetImage(std::string path)
{
	if (path == this->image_path) return;
	this->image_path = path;

	if (path.empty()) {
		this->rs.texture = nullptr;
		return;
	}

	this->rs.texture = &ResourceManager::GetTexture(path);
	upd();
}

void Sprite::SetRowCount(size_t cnt)
{
	row_count = cnt;
	upd();
}

void Sprite::SetColumnCount(size_t cnt)
{
	column_count = cnt;
	upd();
}

void Sprite::SetNumber(size_t num)
{
	number = num;
	upd();
}

void Sprite::SetRow(size_t cnt)
{
	size_t column = GetColumn();
	number = cnt * column_count + column;
	upd();
}

void Sprite::SetColumn(size_t cnt)
{
	size_t row = GetRow();
	number = row * column_count + cnt;
	upd();
}

void Sprite::NextNumber()
{
	number++;
	number %= row_count * column_count;
	upd();
}

void Sprite::SetAnimationTime(float sec)
{
	anim_time = sec;
	total_anim_time = 0;
}

RGBA Sprite::GetColor()
{
	return col;
}

std::string Sprite::GetImage()
{
	return image_path;
}

size_t Sprite::GetRowCount()
{
	return row_count;
}

size_t Sprite::GetColumnCount()
{
	return column_count;
}

size_t Sprite::GetNumber()
{
	return number;
}

size_t Sprite::GetRow()
{
	return number / column_count;
}

size_t Sprite::GetColumn()
{
	return number % column_count;
}


float Sprite::GetAnimationTime()
{
	return anim_time;
}

void Sprite::upd()
{
	//GameObject::NeedDraw = true;
	auto [width, height] = this->rs.texture->getSize();
	float w, h;
	w = (float)width / column_count;
	h = (float)height / row_count;
	size_t r, c;
	r = GetRow();
	c = GetColumn();
	
	this->var[0].texCoords = { c*w, r*h };
	this->var[1].texCoords = { c*w+w, r*h };
	this->var[2].texCoords = { c*w+w, r*h+h };
	this->var[3].texCoords = { c*w, r*h+h };
}


BasicClass* Image::New() { return new Image(); }      
BasicClass* Image::Copy() { return new Image(*this); }

std::string Image::GetName() { return "Image"; }
size_t Image::GetHash() { return typeid(Image).hash_code(); }

void Image::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		rs = RenderStates();
		go = nullptr;
		t = nullptr;
		col = RGBA(255, 255, 255);
		image_path = std::string();
		var = sf::VertexArray(sf::PrimitiveType::TriangleFan, 4);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},
		{ "rs", [&]() { rs = RenderStates(); }},
		{ "go", [&]() { go = nullptr; }},
		{ "t", [&]() { t = nullptr; }},
		{ "col", [&]() { col = RGBA(255, 255, 255); }},
		{ "image_path", [&]() { image_path = std::string(); }},
		{ "var", [&]() { var = sf::VertexArray(sf::PrimitiveType::TriangleFan, 4); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Image::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "rs", SVariable(rs)},
		{ "go", SVariable(go)},
		{ "t", SVariable(t)},
		{ "col", SVariable(col)},
		{ "image_path", SVariable(image_path)},
		{ "var", SVariable(var)},

    };
}
SVariable Image::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "rs", [&]() { return SVariable(rs); }},
		{ "go", [&]() { return SVariable(go); }},
		{ "t", [&]() { return SVariable(t); }},
		{ "col", [&]() { return SVariable(col); }},
		{ "image_path", [&]() { return SVariable(image_path); }},
		{ "var", [&]() { return SVariable(var); }},

    } [name] ();
}

std::vector<std::string> const& Image::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"rs",
		"go",
		"t",
		"col",
		"image_path",
		"var",

    };
    return v;
}

bool Image::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "rs", 
		 "go", 
		 "t", 
		 "col", 
		 "image_path", 
		 "var", 
  
    };
    return v.contains(name);
}



Json Image::Serialize()
{
    return "";
}

void Image::Deserialize(Json const& json)
{
}

Image::_::_() {
    Bridge::componentTable[typeid(Image).hash_code()].name = "Image";
    Bridge::componentTable[typeid(Image).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "rs", 
		 "go", 
		 "t", 
		 "col", 
		 "image_path", 
		 "var", 
  
    };
    Bridge::componentTable[typeid(Image).hash_code()].get = []() { return std::make_shared<Image>(); };
}
Image::_::~_() {
    Bridge::componentTable.erase(typeid(Image).hash_code());
}


BasicClass* Sprite::New() { return new Sprite(); }      
BasicClass* Sprite::Copy() { return new Sprite(*this); }

std::string Sprite::GetName() { return "Sprite"; }
size_t Sprite::GetHash() { return typeid(Sprite).hash_code(); }

void Sprite::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		column_count = size_t(1);
		row_count = size_t(1);
		number = size_t(0);
		anim_time = float(0);
		total_anim_time = float(0);
		col = RGBA(255, 255, 255);
		image_path = std::string();
		var = sf::VertexArray(sf::PrimitiveType::TriangleFan, 4);
		rs = RenderStates();

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},
		{ "column_count", [&]() { column_count = size_t(1); }},
		{ "row_count", [&]() { row_count = size_t(1); }},
		{ "number", [&]() { number = size_t(0); }},
		{ "anim_time", [&]() { anim_time = float(0); }},
		{ "total_anim_time", [&]() { total_anim_time = float(0); }},
		{ "col", [&]() { col = RGBA(255, 255, 255); }},
		{ "image_path", [&]() { image_path = std::string(); }},
		{ "var", [&]() { var = sf::VertexArray(sf::PrimitiveType::TriangleFan, 4); }},
		{ "rs", [&]() { rs = RenderStates(); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Sprite::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "column_count", SVariable(column_count)},
		{ "row_count", SVariable(row_count)},
		{ "number", SVariable(number)},
		{ "anim_time", SVariable(anim_time)},
		{ "total_anim_time", SVariable(total_anim_time)},
		{ "col", SVariable(col)},
		{ "image_path", SVariable(image_path)},
		{ "var", SVariable(var)},
		{ "rs", SVariable(rs)},

    };
}
SVariable Sprite::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "column_count", [&]() { return SVariable(column_count); }},
		{ "row_count", [&]() { return SVariable(row_count); }},
		{ "number", [&]() { return SVariable(number); }},
		{ "anim_time", [&]() { return SVariable(anim_time); }},
		{ "total_anim_time", [&]() { return SVariable(total_anim_time); }},
		{ "col", [&]() { return SVariable(col); }},
		{ "image_path", [&]() { return SVariable(image_path); }},
		{ "var", [&]() { return SVariable(var); }},
		{ "rs", [&]() { return SVariable(rs); }},

    } [name] ();
}

std::vector<std::string> const& Sprite::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"column_count",
		"row_count",
		"number",
		"anim_time",
		"total_anim_time",
		"col",
		"image_path",
		"var",
		"rs",

    };
    return v;
}

bool Sprite::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "column_count", 
		 "row_count", 
		 "number", 
		 "anim_time", 
		 "total_anim_time", 
		 "col", 
		 "image_path", 
		 "var", 
		 "rs", 
  
    };
    return v.contains(name);
}



Json Sprite::Serialize()
{
    return "";
}

void Sprite::Deserialize(Json const& json)
{
}

Sprite::_::_() {
    Bridge::componentTable[typeid(Sprite).hash_code()].name = "Sprite";
    Bridge::componentTable[typeid(Sprite).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "column_count", 
		 "row_count", 
		 "number", 
		 "anim_time", 
		 "total_anim_time", 
		 "col", 
		 "image_path", 
		 "var", 
		 "rs", 
  
    };
    Bridge::componentTable[typeid(Sprite).hash_code()].get = []() { return std::make_shared<Sprite>(); };
}
Sprite::_::~_() {
    Bridge::componentTable.erase(typeid(Sprite).hash_code());
}
