#pragma	once
#include <Engine/System/Component.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Events/IEventWindow.hpp>
#include <Engine/System/Logger.hpp>
#include <Engine/System/Time.hpp>
#include <Engine/Components/2D/Drawers.hpp>


struct MainWindow : virtual public Object, public Component, 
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

	void OnKeyPress(KeyData kd) override
	{
		switch (kd.code)
		{
		case sf::Keyboard::Num1:
			updateTime.SetFps(30);
			Logger::LogInfo("Set 30 FPS");
			break;
		case sf::Keyboard::Num2:
			updateTime.SetFps(60);
			Logger::LogInfo("Set 60 FPS");
			break;
		case sf::Keyboard::Num3:
			updateTime.SetFps(90);
			Logger::LogInfo("Set 90 FPS");
			break;
		case sf::Keyboard::Num4:
			updateTime.SetFps(144);
			Logger::LogInfo("Set 144 FPS");
			break;
		case sf::Keyboard::Num0:
			updateTime.SetFps(0);
			Logger::LogInfo("Unset limit FPS");
			break;
		case sf::Keyboard::Num5:
			Logger::LogInfo("Set VSync");
			break;
		case sf::Keyboard::Num6:
			Logger::LogInfo("Unset VSync");
			break;
		}
	}

	void OnWindowClosed() override {
		Windower::Close();
	}

	EMPTYCLASSREGISTER(MainWindow)
};