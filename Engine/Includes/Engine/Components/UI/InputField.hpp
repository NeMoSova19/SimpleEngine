#pragma once
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Components/UI/Text.hpp>
#include <SFML/Window/Event.hpp>
#include <functional>
#include <vector>

class InputField : public virtual BasicClass, public Text, 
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

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};