#include <Engine/Components/UI/InputField.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/System/Time.hpp>

void InputField::OnCreate()
{
	Text::OnCreate();
	//Text::SetHorizontalOverflow(HorizontalOverflow::Wrapping);
	OnMouseMove();
}

void InputField::Update()
{
	Text::Update();
	d_time += Time::GetElapsedTime();
	if (d_time >= 0.5f) {
		d_time -= 0.5f;
		m_blink ^= 1;
	}
	
	if (m_blink && m_selected) {
		sf::RectangleShape rs({ 3.f,(float)GetCharacterSize() });
		rs.setFillColor(RGBA::Red);
		Vector2 pos;
		if (!sfText.getString().toWideString().empty()) {
			pos = (Vector2)this->sfText.getPosition() + Vector2(this->aabb.left + this->aabb.width * ((float)this->cursor / this->rawText.size()), 0);
			pos.y = gameObject->transform->GetY(Transform::Type::Global, Transform::Point::CC) - GetCharacterSize() / 2.f;
		}
		else
			pos = gameObject->transform->GetPosition(Transform::Type::Global, Transform::Point::CC) - Vector2(0,GetCharacterSize()/2.f);
		rs.setPosition(pos);
		Windower::Draw(rs);
	}
}

void InputField::OnEditable(IEventOnEditable::State s)
{
	Text::OnEditable(s);
	OnMouseMove();
}

void InputField::OnMousePressObject(MouseButton key)
{
	float dx = SuperMouse::MappedPos().x - sfText.getPosition().x;
	int new_pos = static_cast<int>(dx / (sfText.getLocalBounds().width / rawText.size()));
	if (new_pos < 0) new_pos = 0;
	else if (new_pos > rawText.size()) new_pos = (int)rawText.size();
	cursor = new_pos;
	m_blink = true;
	d_time = 0;
	m_selected = true;
	//for (auto& u : FOnMousePress) {
	//	u(this, key);
	//}
	//if (gameObject->GetComponent<Image>())
	//	gameObject->GetComponent<Image>()->SetColor(RGBA::Green);
}

void InputField::OnMousePressOutObject(MouseButton)
{
	m_blink = false;
	d_time = 0;
	m_selected = false;
}

void InputField::OnMouseEnterObject()
{
	Windower::SetMouseCursor(MouseCursor::Text);
}

void InputField::OnMouseLeaveObject()
{
	Windower::SetMouseCursor(MouseCursor::Default);
}


void InputField::OnKeyPress(sf::Event::KeyEvent key)
{
	if (m_selected) {
		if (key.code == sf::Keyboard::Enter) {
			m_selected = false;
			//CallbackOnTextEnter();
			//CallbackOnTextOffFocus();
			for (auto u : FOnTextSet) {
				u(this);
			}
			return;
		}
		if (key.code == sf::Keyboard::Escape) {
			m_selected = false;
			//CallbackOnTextEnter();
			//CallbackOnTextOffFocus();
			return;
		}
		if (key.code == sf::Keyboard::Backspace) {
			d_time = 0;
			m_blink = true;
			if (!rawText.empty()) {
				if (cursor > 0 && cursor <= rawText.size()) {
					rawText.erase(rawText.begin() + cursor - 1);
					SetText(rawText);
					cursor--;
					for (auto u : FOnTextChanged) {
						u(this);
					}
				}
			}
			m_canInput = false;
			//CallbackOnTextUpdated();
			return;
		}
		if (key.code == sf::Keyboard::Delete) {
			d_time = 0;
			m_blink = true;
			if (!rawText.empty()) {
				if (cursor >= 0 && cursor < rawText.size()) {
					rawText.erase(rawText.begin() + cursor);
					SetText(rawText);
					for (auto u : FOnTextChanged) {
						u(this);
					}
				}
			}
			m_canInput = false;
			//CallbackOnTextUpdated();
			return;
		}
		if (key.control) {
			m_canInput = false;
			return;
		}

		m_canInput = true;
		d_time = 0;
		m_blink = true;

		if (key.code == sf::Keyboard::Left) {
			if (cursor > 0) {
				cursor--;
				d_time = 0;
				//m_blink = true;
			}
			return;
		}
		if (key.code == sf::Keyboard::Right) {
			if (cursor < sfText.getString().toWideString().size()) {
				cursor++;
				d_time = 0;
				//m_blink = true;
			}
			return;
		}
	}
}

void InputField::OnTextEnter(sf::Event::TextEvent _te)
{
	if (m_selected && m_canInput) {
		//std::wcout << e.key.code << '\n';
		rawText.insert(rawText.begin() + cursor, static_cast<wchar_t>(_te.unicode));
		SetText(rawText);
		cursor++;
		d_time = 0;
		//CallbackOnTextUpdated();
		for (auto u : FOnTextChanged) {
			u(this);
		}
	}
}

bool InputField::IsSelected() const
{
	return m_selected;
}

void InputField::UnSelect()
{
	m_selected = false;
}

void InputField::SetCallbackOnTextChanged(std::function<void(InputField*)> f)
{
	FOnTextChanged.push_back(f);
}

void InputField::SetCallbackOnTextSet(std::function<void(InputField*)> f)
{
	FOnTextSet.push_back(f);
}


BasicClass* InputField::New() { return new InputField(); }      
BasicClass* InputField::Copy() { return new InputField(*this); }

std::string InputField::GetName() { return "InputField"; }
size_t InputField::GetHash() { return typeid(InputField).hash_code(); }

void InputField::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		IsActive = bool(true);
		gameObject = nullptr;
		sfText = sf::Text();
		rawText = std::wstring();
		modText = std::wstring();
		m_font = std::string("Fonts/times.ttf");
		m_alig_H = AlignmentHorizontal(AlignmentHorizontal::Center);
		m_alig_V = AlignmentVertical(AlignmentVertical::Center);
		horizontalOverflow = HorizontalOverflow(HorizontalOverflow::Overflow);
		verticalOverflow = VerticalOverflow(VerticalOverflow::Overflow);
		margin = Margin();
		aabb = sf::FloatRect();
		m_normalWidth = float(100.F);
		users = std::vector<GameObject *>();
		now_user = size_t(0);
		selected_user = size_t(0);
		grabData = GrabData();
		m_selected = bool(false);
		m_blink = bool(true);
		m_canInput = bool(true);
		cursor = int(0);
		d_time = float(0.);
		FOnTextChanged = std::vector<std::function<void (InputField *)>>();
		FOnTextSet = std::vector<std::function<void (InputField *)>>();
		FOnSelected = std::vector<std::function<void (InputField *)>>();
		FOnDeselected = std::vector<std::function<void (InputField *)>>();

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "IsActive", [&]() { IsActive = bool(true); }},
		{ "gameObject", [&]() { gameObject = nullptr; }},
		{ "sfText", [&]() { sfText = sf::Text(); }},
		{ "rawText", [&]() { rawText = std::wstring(); }},
		{ "modText", [&]() { modText = std::wstring(); }},
		{ "m_font", [&]() { m_font = std::string("Fonts/times.ttf"); }},
		{ "m_alig_H", [&]() { m_alig_H = AlignmentHorizontal(AlignmentHorizontal::Center); }},
		{ "m_alig_V", [&]() { m_alig_V = AlignmentVertical(AlignmentVertical::Center); }},
		{ "horizontalOverflow", [&]() { horizontalOverflow = HorizontalOverflow(HorizontalOverflow::Overflow); }},
		{ "verticalOverflow", [&]() { verticalOverflow = VerticalOverflow(VerticalOverflow::Overflow); }},
		{ "margin", [&]() { margin = Margin(); }},
		{ "aabb", [&]() { aabb = sf::FloatRect(); }},
		{ "m_normalWidth", [&]() { m_normalWidth = float(100.F); }},
		{ "users", [&]() { users = std::vector<GameObject *>(); }},
		{ "now_user", [&]() { now_user = size_t(0); }},
		{ "selected_user", [&]() { selected_user = size_t(0); }},
		{ "grabData", [&]() { grabData = GrabData(); }},
		{ "m_selected", [&]() { m_selected = bool(false); }},
		{ "m_blink", [&]() { m_blink = bool(true); }},
		{ "m_canInput", [&]() { m_canInput = bool(true); }},
		{ "cursor", [&]() { cursor = int(0); }},
		{ "d_time", [&]() { d_time = float(0.); }},
		{ "FOnTextChanged", [&]() { FOnTextChanged = std::vector<std::function<void (InputField *)>>(); }},
		{ "FOnTextSet", [&]() { FOnTextSet = std::vector<std::function<void (InputField *)>>(); }},
		{ "FOnSelected", [&]() { FOnSelected = std::vector<std::function<void (InputField *)>>(); }},
		{ "FOnDeselected", [&]() { FOnDeselected = std::vector<std::function<void (InputField *)>>(); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> InputField::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "sfText", SVariable(sfText)},
		{ "rawText", SVariable(rawText)},
		{ "modText", SVariable(modText)},
		{ "m_font", SVariable(m_font)},
		{ "m_alig_H", SVariable(m_alig_H)},
		{ "m_alig_V", SVariable(m_alig_V)},
		{ "horizontalOverflow", SVariable(horizontalOverflow)},
		{ "verticalOverflow", SVariable(verticalOverflow)},
		{ "margin", SVariable(margin)},
		{ "aabb", SVariable(aabb)},
		{ "m_normalWidth", SVariable(m_normalWidth)},
		{ "users", SVariable(users)},
		{ "now_user", SVariable(now_user)},
		{ "selected_user", SVariable(selected_user)},
		{ "grabData", SVariable(grabData)},
		{ "m_selected", SVariable(m_selected)},
		{ "m_blink", SVariable(m_blink)},
		{ "m_canInput", SVariable(m_canInput)},
		{ "cursor", SVariable(cursor)},
		{ "d_time", SVariable(d_time)},
		{ "FOnTextChanged", SVariable(FOnTextChanged)},
		{ "FOnTextSet", SVariable(FOnTextSet)},
		{ "FOnSelected", SVariable(FOnSelected)},
		{ "FOnDeselected", SVariable(FOnDeselected)},

    };
}
SVariable InputField::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "sfText", [&]() { return SVariable(sfText); }},
		{ "rawText", [&]() { return SVariable(rawText); }},
		{ "modText", [&]() { return SVariable(modText); }},
		{ "m_font", [&]() { return SVariable(m_font); }},
		{ "m_alig_H", [&]() { return SVariable(m_alig_H); }},
		{ "m_alig_V", [&]() { return SVariable(m_alig_V); }},
		{ "horizontalOverflow", [&]() { return SVariable(horizontalOverflow); }},
		{ "verticalOverflow", [&]() { return SVariable(verticalOverflow); }},
		{ "margin", [&]() { return SVariable(margin); }},
		{ "aabb", [&]() { return SVariable(aabb); }},
		{ "m_normalWidth", [&]() { return SVariable(m_normalWidth); }},
		{ "users", [&]() { return SVariable(users); }},
		{ "now_user", [&]() { return SVariable(now_user); }},
		{ "selected_user", [&]() { return SVariable(selected_user); }},
		{ "grabData", [&]() { return SVariable(grabData); }},
		{ "m_selected", [&]() { return SVariable(m_selected); }},
		{ "m_blink", [&]() { return SVariable(m_blink); }},
		{ "m_canInput", [&]() { return SVariable(m_canInput); }},
		{ "cursor", [&]() { return SVariable(cursor); }},
		{ "d_time", [&]() { return SVariable(d_time); }},
		{ "FOnTextChanged", [&]() { return SVariable(FOnTextChanged); }},
		{ "FOnTextSet", [&]() { return SVariable(FOnTextSet); }},
		{ "FOnSelected", [&]() { return SVariable(FOnSelected); }},
		{ "FOnDeselected", [&]() { return SVariable(FOnDeselected); }},

    } [name] ();
}

std::vector<std::string> const& InputField::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"sfText",
		"rawText",
		"modText",
		"m_font",
		"m_alig_H",
		"m_alig_V",
		"horizontalOverflow",
		"verticalOverflow",
		"margin",
		"aabb",
		"m_normalWidth",
		"users",
		"now_user",
		"selected_user",
		"grabData",
		"m_selected",
		"m_blink",
		"m_canInput",
		"cursor",
		"d_time",
		"FOnTextChanged",
		"FOnTextSet",
		"FOnSelected",
		"FOnDeselected",

    };
    return v;
}

bool InputField::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "sfText", 
		 "rawText", 
		 "modText", 
		 "m_font", 
		 "m_alig_H", 
		 "m_alig_V", 
		 "horizontalOverflow", 
		 "verticalOverflow", 
		 "margin", 
		 "aabb", 
		 "m_normalWidth", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "m_selected", 
		 "m_blink", 
		 "m_canInput", 
		 "cursor", 
		 "d_time", 
		 "FOnTextChanged", 
		 "FOnTextSet", 
		 "FOnSelected", 
		 "FOnDeselected", 
  
    };
    return v.contains(name);
}



Json InputField::Serialize()
{
    return "";
}

void InputField::Deserialize(Json const& json)
{
}

InputField::_::_() {
    Bridge::componentTable[typeid(InputField).hash_code()].name = "InputField";
    Bridge::componentTable[typeid(InputField).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "sfText", 
		 "rawText", 
		 "modText", 
		 "m_font", 
		 "m_alig_H", 
		 "m_alig_V", 
		 "horizontalOverflow", 
		 "verticalOverflow", 
		 "margin", 
		 "aabb", 
		 "m_normalWidth", 
		 "users", 
		 "now_user", 
		 "selected_user", 
		 "grabData", 
		 "m_selected", 
		 "m_blink", 
		 "m_canInput", 
		 "cursor", 
		 "d_time", 
		 "FOnTextChanged", 
		 "FOnTextSet", 
		 "FOnSelected", 
		 "FOnDeselected", 
  
    };
    Bridge::componentTable[typeid(InputField).hash_code()].get = []() { return std::make_shared<InputField>(); };
}
InputField::_::~_() {
    Bridge::componentTable.erase(typeid(InputField).hash_code());
}
