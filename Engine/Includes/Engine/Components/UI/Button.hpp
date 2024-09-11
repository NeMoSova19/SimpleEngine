#pragma once
#include <Engine/System/SuperMouse.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/System/Events.hpp>
#include <functional>
#include <Engine/Settings.hpp>

struct VISUALIZER_DLL Button : public Component, public IEventMouse, public IEventOnEditable
{
	// Events
protected:
	void Start() override;
	void OnEditable(IEventOnEditable::State) override;
	void OnMousePressObject(MouseButton) override;
	void OnMouseReleaseObject(MouseButton) override;
	void OnMouseEnterObject() override;
	void OnMouseLeaveObject() override;

public:

	// Setters
	void SetCallbackOnPress(std::function<void(Button*, MouseButton)> f);
	void SetCallbackOnRelease(std::function<void(Button*, MouseButton)> f);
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

	std::vector<std::function<void(Button*, MouseButton)>> FOnMousePress;
	std::vector<std::function<void(Button*, MouseButton)>> FOnMouseRelease;
	std::vector<std::function<void(Button*)>> FOnMouseEnter;
	std::vector<std::function<void(Button*)>> FOnMouseExit;

protected:
	RGBA HoverColor{ 0,0,0,40};
	RGBA TouchColor{ 0,0,0,80 };
	RGBA NormalColor{ RGBA::White };
	
	bool _IsPressed { false };

public:
	virtual size_t GetHash() { return typeid(Button).hash_code(); }
private:
	static int ini();
	static inline int _{ ini() };
};