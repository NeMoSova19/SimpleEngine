#pragma	once
#include <Engine/System/Component.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Events/IEventWindow.hpp>
#include <Engine/System/Logger.hpp>

struct MainWindow : virtual public Object, public Component, public IWindowClosedHandler, public IKeyboardPressHandler
{
	//Main() {
	//	//Windower::AddEventCallback(sf::Event::EventType::Closed, [&](sf::Event) {CloseWindow(); });
	//	//Windower::AddEventCallback(sf::Event::EventType::KeyPressed, [](sf::Event e) 
	//	//	{
	//	//		if (!e.key.control) 
	//	//			return; 
	//	//		if (e.key.code == sf::Keyboard::Key::S) 
	//	//		{ 
	//	//			//Saver::Save(); 
	//	//			std::cout << "Saved\n"; 
	//	//		}
	//	//	}
	//	//);
	//}

	// Унаследовано через IKeyboardPressHandler
	void OnKeyPress(KeyData kd) override
	{
		switch (kd.code)
		{
		case sf::Keyboard::Num1:
			Windower::SetFrameRate(30);
			Logger::LogInfo("Set 30 FPS");
			break;
		case sf::Keyboard::Num2:
			Windower::SetFrameRate(60);
			Logger::LogInfo("Set 60 FPS");
			break;
		case sf::Keyboard::Num3:
			Windower::SetFrameRate(90);
			Logger::LogInfo("Set 90 FPS");
			break;
		case sf::Keyboard::Num4:
			Windower::SetFrameRate(144);
			Logger::LogInfo("Set 144 FPS");
			break;
		case sf::Keyboard::Num0:
			Windower::SetFrameRate(0);
			Logger::LogInfo("Unset limit FPS");
			break;
		case sf::Keyboard::Num5:
			Windower::SetVerticalSync(true);
			Logger::LogInfo("Set VSync");
			break;
		case sf::Keyboard::Num6:
			Windower::SetVerticalSync(false);
			Logger::LogInfo("Unset VSync");
			break;
		}
	}

	// Унаследовано через IWindowClosedHandler
	void OnWindowClosed() override {
		Windower::Close();
	}

	AUTOCOMPLITEDCODE(MainWindow)
};