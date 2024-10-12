#pragma once
#include <Engine/System/Component.hpp>
#include <functional>
#include <Engine/Settings.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Events/IEventOnEditable.hpp>


struct VISUALIZER_DLL Button :  public virtual BasicClass, public Component, 
	public IEventOnEditable,
	public IMousePressObjectHandler,
	public IMouseReleaseObjectHandler,
	public IMouseEnterObjectHandler,
	public IMouseLeaveObjectHandler
{
	// Events
protected:
	void Start() override;
	void OnEditable(IEventOnEditable::State) override;
	void OnMousePressObject(MouseData) override;
	void OnMouseReleaseObject(MouseData) override;
	void OnMouseEnterObject(MouseData) override;
	void OnMouseLeaveObject(MouseData) override;

public:

	// Setters
	void SetCallbackOnPress(std::function<void(Button*, MouseData)> f);
	void SetCallbackOnRelease(std::function<void(Button*, MouseData)> f);
	void SetCallbackOnEnter(std::function<void(Button*)> f);
	void SetCallbackOnExit(std::function<void(Button*)> f);
	void SetNormalColor(RGBA c);
	void SetHoverColor(RGBA c);
	void SetTouchColor(RGBA c);


	// Getters
	RGBA GetNormalColor() const;
	RGBA GetHoverColor() const;
	RGBA GetTouchColor() const;

private:

	std::vector<std::function<void(Button*, MouseData)>> FOnMousePress;
	std::vector<std::function<void(Button*, MouseData)>> FOnMouseRelease;
	std::vector<std::function<void(Button*)>> FOnMouseEnter;
	std::vector<std::function<void(Button*)>> FOnMouseExit;

protected:
	RGBA HoverColor{ 0,0,0,40};
	RGBA TouchColor{ 0,0,0,80 };
	RGBA NormalColor{ RGBA::White };
	
	bool _IsPressed { false };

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