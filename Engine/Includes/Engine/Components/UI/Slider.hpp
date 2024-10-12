#pragma once
#include <Engine/System/Component.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <functional>

struct Slider :  public virtual BasicClass, public Component,
	public IMousePressObjectHandler,
	public IMouseReleaseHandler,
	public IMouseMoveHandler,
	public IEventOnEditable
{
public:
	// Setters

	// 0..1
	void SetValueAbs(float _value); 
	// from .. to
	void SetValue(float _value); 
	void SetMinValue(float _min);
	void SetMaxValue(float _max);
	void SetWholeValue(bool _b);

	// Getters
	
	// 0..1
	float GetValueAbs();
	// from .. to
	float GetValue();
	float GetMinValue();
	float GetMaxValue();
	bool  GetWholeValue();

	// Callbacks
	void SetCallbackOnValueChanged(std::function<void(Slider*)> f);

protected:
	// Events
	void Awake() override;
	void OnMousePressObject(MouseData) override;
	void OnMouseRelease(MouseData) override;
	void OnMouseMove(MouseData) override;
	void OnEditable(IEventOnEditable::State) override;


private:
	std::shared_ptr<GameObject> cursor;
	std::shared_ptr<GameObject> fill;
	bool clicked{ false };
	float value{ 0 }; // 0..1
	bool whole{ false };
	float from{ 0 }, to{ 1 };

	static inline float __Standart_cursor_width{ 20 };

	std::vector<std::function<void(Slider*)>> FOnValueChanged;

	void upd1();
	void upd2();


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