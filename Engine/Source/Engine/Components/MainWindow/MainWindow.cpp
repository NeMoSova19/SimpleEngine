#include <Engine/Components/MainWindow/MainWindow.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Engine/Debug/Logger.hpp>

void MainWindow::OnKeyPress(KeyData kd)
{
	switch (kd.code)
	{
	case sf::Keyboard::S:
		if (kd.control) {
			Logger::LogWarn("Save start...");
			SceneManager::Save();
			Logger::LogWarn("Saved");
		}
		break;
	case sf::Keyboard::F1:
		updateTime.SetFps(30);
		Logger::LogInfo("Set 30 FPS");
		break;
	case sf::Keyboard::F2:
		updateTime.SetFps(60);
		Logger::LogInfo("Set 60 FPS");
		break;
	case sf::Keyboard::F3:
		updateTime.SetFps(90);
		Logger::LogInfo("Set 90 FPS");
		break;
	case sf::Keyboard::F4:
		updateTime.SetFps(144);
		Logger::LogInfo("Set 144 FPS");
		break;
	case sf::Keyboard::F5:
		Logger::LogInfo("Set VSync");
		break;
	case sf::Keyboard::F6:
		Logger::LogInfo("Unset VSync");
		break;
	case sf::Keyboard::F7:
		updateTime.SetFps(0);
		Logger::LogInfo("Unset limit FPS");
		break;
	}
}

void MainWindow::OnWindowLostFocus() {
	updateTime.SetFps(30);
}

void MainWindow::OnWindowGainedFocus() {
	updateTime.SetFps(144);
}

void MainWindow::OnWindowClosed() {
	Windower::Close();
}