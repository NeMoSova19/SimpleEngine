#pragma	once
#include <Engine/Core/Component.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Events/IEventWindow.hpp>
#include <Engine/Events/IEventKeyboard.hpp>
#include <Engine/Window/Time.hpp>
#include <Engine/Events/Subscribe.hpp>
#include <Engine/Input/DualSense.hpp>
#include <Editor/Settings.hpp>

struct EDITOR_API MainWindow : public Component
{
	void Awake() override;

private:
	void OnKeyPress(KeyData kd);

	void OnControllerButtonPress(DualSenseManager::ButtonData bd);

	void OnStick(DualSenseManager::StickData sd);
	
	void OnHistoryChanged();

	void OnWindowClosed();

	void OnWindowLostFocus();

	void OnWindowGainedFocus();

	//size_t savedStep{ 0 };
	Subscribe mainWindow_sub;

	CLASSREGISTER1(MainWindow)
	ADDBASES(Component)
	CLASSREGISTER2
};