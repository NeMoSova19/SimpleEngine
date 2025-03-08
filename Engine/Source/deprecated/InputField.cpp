#include <Engine/Components/UI/InputField.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/System/Time.hpp>

void InputField::Awake()
{
	TextComponent::Awake();
	//Text::SetHorizontalOverflow(HorizontalOverflow::Wrapping);
}

void InputField::Update()
{
	TextComponent::Update();
	//d_time += Time::GetDeltaTime();
	//if (d_time >= 0.5f) {
	//	d_time -= 0.5f;
	//	m_blink ^= 1;
	//}
	
	if (m_blink && m_selected) {
		sf::RectangleShape rs({ 3.f,(float)GetCharacterSize() });
		rs.setFillColor(RGBA::Red);
		Vector2 pos;
		if (!sfText.getString().toWideString().empty()) {
			pos = (Vector2)this->sfText.getPosition() + Vector2(this->aabb.left + this->aabb.width * ((float)this->cursor / this->rawText.size()), 0);
			pos.y = GetGameObject()->transform->GetY(Transform::Type::Global, Transform::Point::CC) - GetCharacterSize() / 2.f;
		}
		else
			pos = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::CC) - Vector2(0,GetCharacterSize()/2.f);
		rs.setPosition(pos);
		//Windower::Draw(rs);
	}
}

void InputField::OnEditable(IEventOnEditable::State s)
{
	TextComponent::OnEditable(s);
}

void InputField::OnMousePressObject(MouseData)
{
	// float dx = SuperMouse::MappedPos().x - sfText.getPosition().x;
	// int new_pos = static_cast<int>(dx / (sfText.getLocalBounds().width / rawText.size()));
	// if (new_pos < 0) new_pos = 0;
	// else if (new_pos > rawText.size()) new_pos = (int)rawText.size();
	// cursor = new_pos;
	// m_blink = true;
	// d_time = 0;
	// m_selected = true;
	// //for (auto& u : FOnMousePress) {
	// //	u(this, key);
	// //}
	// //if (GetGameObject()->GetComponent<Image>())
	// //	GetGameObject()->GetComponent<Image>()->SetColor(RGBA::Green);
}

void InputField::OnMousePressOutObject(MouseData)
{
	m_blink = false;
	d_time = 0;
	m_selected = false;
}

void InputField::OnMouseEnterObject(MouseData)
{
	Windower::SetMouseCursor(MouseCursor::Text);
}

void InputField::OnMouseLeaveObject(MouseData)
{
	Windower::SetMouseCursor(MouseCursor::Default);
}


void InputField::OnKeyPress(KeyData key)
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

void InputField::OnTextEnter(TextData _te)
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