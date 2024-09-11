#pragma once
#include <Engine/Components/UI/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <functional>
#include <vector>

class InputField : public Text, public IEventMouse, public IEventKeyboard
{
// Events
private:
	void OnCreate() override;
	void Update() override;
	void OnEditable(IEventOnEditable::State) override;

	void OnMousePressObject(MouseButton) override;
	void OnMousePressOutObject(MouseButton) override;
	void OnMouseEnterObject() override;
	void OnMouseLeaveObject() override;

	void OnKeyPress(sf::Event::KeyEvent) override;
	void OnTextEnter(sf::Event::TextEvent) override;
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

public:
	virtual size_t GetHash() { return typeid(InputField).hash_code(); }
private:
	static int ini();
	static inline int _{ ini() };
};