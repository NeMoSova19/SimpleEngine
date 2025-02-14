#pragma	once
#include <Engine/System/Component.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Events/IEventWindow.hpp>
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/System/Logger.hpp>
#include <Engine/System/Time.hpp>
#include <Engine/Components/2D/Drawers.hpp>


struct MainWindow : public Component, 
	public virtual IWindowClosedHandler, 
	public virtual IKeyboardPressHandler,
	public virtual IWindowGainedFocusHandler,
	public virtual IWindowLostFocusHandler
{
	
	void OnWindowLostFocus() override {
		updateTime.SetFps(30);
	}

	void OnWindowGainedFocus() override {
		updateTime.SetFps(144);
	}

	void OnKeyPress(KeyData kd) override;

	void OnWindowClosed() override {
		Windower::Close();
	}

	CLASSREGISTER1(MainWindow)
	ADDBASE(Component)
	CLASSREGISTER2()
};