#pragma once
#include <functional>
//#include <Engine/Settings.hpp>
#include <Engine/Core/Color.hpp>
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventMouse.hpp>
#include <Engine/Events/IEventOnEditable.hpp>


struct Button : public Component, 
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

	CLASSREGISTER1(Button)
	PATHFORCOMPONENT("UI/")
	ADDBASES(Button, Component)
	DEFINEVAR(Button, _IsPressed)
	DEFINEVAR(Button, NormalColor)
	DEFINEVAR(Button, HoverColor)
	DEFINEVAR(Button, TouchColor)
	CLASSREGISTER2(Button)
};