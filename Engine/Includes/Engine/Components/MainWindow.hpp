#pragma	once
#include <Engine/System/Component.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Events/IEventWindow.hpp>
#include <Engine/System/Logger.hpp>
#include <Engine/Components/2D/Drawers.hpp>


struct MainWindow : virtual public Object, public Component, 
	public virtual GraphicBase, 
	public virtual IWindowClosedHandler, 
	public virtual IKeyboardPressHandler
{

	void OnGUI() override {
		ImGuiIO& io = ImGui::GetIO();

		static float f = 0.0f;
		static int r = 0;
		static int counter = 0;

		ImGui::Begin("Statistics", 0, ImGuiWindowFlags_::ImGuiWindowFlags_NoMove | ImGuiWindowFlags_::ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_::ImGuiWindowFlags_NoResize);                          // Create a window called "Hello, world!" and append into it.

		ImGui::SetWindowPos(ImVec2(0.f, 0.f));

		//ImGui::Text("This is some useful text.");
		//
		//ImGui::SliderFloat("float", &f, 0.0f, 1.0f);          
		//ImGui::SliderInt("Integer", &r, 0, 10);
		//
		//if (ImGui::Button("Button"))
		//	counter++;
		//
		//ImGui::SameLine();
		//ImGui::Text("counter = %d", counter);
		
		ImGui::Text(std::format("Update average {:.3} ms/frame ({} FPS)", updateTime.GetUpdateTimeNow().count()/1000000.f, updateTime.GetFpsNow()).c_str());
		ImGui::Text(std::format("Fixed  average {:.3} ms/frame ({} FPS)", fixedUpdateTime.GetUpdateTimeNow().count()/1000000.f, fixedUpdateTime.GetFpsNow()).c_str());

		ImGui::End();
	}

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