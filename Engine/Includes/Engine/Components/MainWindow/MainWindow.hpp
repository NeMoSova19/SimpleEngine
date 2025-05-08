#pragma	once
#include <Engine/Core/Component.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Events/IEventWindow.hpp>
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Window/Time.hpp>
#include <Engine/Events/Subscribe.hpp>


struct MainWindow : public Component
{
	void Awake() override;

	void OnKeyPress(KeyData kd);
	
	void OnWindowClosed();

	void OnWindowLostFocus();

	void OnWindowGainedFocus();

private:
	Subscribe mainWindow_sub;

	CLASSREGISTER1(MainWindow)
	ADDBASES(MainWindow, Component)
	CLASSREGISTER2(MainWindow)
};