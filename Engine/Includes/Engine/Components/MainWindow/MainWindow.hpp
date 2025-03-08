#pragma	once
#include <Engine/Core/Component.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Events/IEventWindow.hpp>
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Window/Time.hpp>


struct MainWindow : public Component, 
	public virtual IWindowClosedHandler, 
	public virtual IKeyboardPressHandler,
	public virtual IWindowGainedFocusHandler,
	public virtual IWindowLostFocusHandler
{
	
	void OnWindowLostFocus() override;

	void OnWindowGainedFocus() override;

	void OnKeyPress(KeyData kd) override;

	void OnWindowClosed() override;

	CLASSREGISTER1(MainWindow)
	ADDBASE(Component)
	CLASSREGISTER2()
};