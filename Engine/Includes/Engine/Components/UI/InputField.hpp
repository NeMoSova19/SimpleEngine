#pragma once
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Components/UI/UIText.hpp>
#include <SFML/Window/Event.hpp>
#include <functional>
#include <vector>

class InputField : public virtual Object, public TextComponent, 
	public IKeyboardPressHandler,
	public IKeyboardTextEnterHandler,
	public IMousePressObjectHandler,
	public IMousePressOutObjectHandler,
	public IMouseEnterObjectHandler,
	public IMouseLeaveObjectHandler
{
// Events
private:
	void Awake() override;
	void Update() override;
	void OnEditable(IEventOnEditable::State) override;

	void OnMousePressObject(MouseData) override;
	void OnMousePressOutObject(MouseData) override;
	void OnMouseEnterObject(MouseData) override;
	void OnMouseLeaveObject(MouseData) override;

	void OnKeyPress(KeyData) override;
	void OnTextEnter(TextData) override;
public:
	bool IsSelected() const;
	void UnSelect();

	// Callbacks
	void SetCallbackOnTextChanged(std::function<void(InputField*)> f);
	void SetCallbackOnTextSet(std::function<void(InputField*)> f);

private:
// Text
	bool m_selected{ false }, m_blink{ true }, m_canInput{ true };
	int cursor{ 0 };
	float d_time{ 0. };
	std::vector<std::function<void(InputField*)>> FOnTextChanged;
	std::vector<std::function<void(InputField*)>> FOnTextSet;
	std::vector<std::function<void(InputField*)>> FOnSelected;
	std::vector<std::function<void(InputField*)>> FOnDeselected;

	EMPTYCLASSREGISTER(InputField)
};