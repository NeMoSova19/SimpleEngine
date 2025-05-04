#include <Engine/Components/MainWindow/MainWindow.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Events/WindowModule.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>

void MainWindow::Awake() {
	mainWindow_sub += WindowModule::onWindowClosed.Add(this, &MainWindow::OnWindowClosed);
	mainWindow_sub += WindowModule::onWindowLostFocus.Add(this, &MainWindow::OnWindowLostFocus);
	mainWindow_sub += WindowModule::onWindowGainedFocus.Add(this, &MainWindow::OnWindowGainedFocus);
	mainWindow_sub += KeyboardModule::onKeyPress.Add(this, &MainWindow::OnKeyPress);
}

void MainWindow::OnKeyPress(KeyData kd)
{
	switch (kd.code)
	{
	case Keyboard::Key::S:
		if (kd.control) {
			if (!(OverViewPortGUI::physicsActive || OverViewPortGUI::pause)) {
				Logger::LogWarn("Save start...");
				SceneManager::Save();
				Logger::LogWarn("Saved");
			}
		}
		break;
	case Keyboard::Key::F1:
		updateTime.SetFps(30);
		Logger::LogInfo("Set 30 FPS");
		break;
	case Keyboard::Key::F2:
		updateTime.SetFps(60);
		Logger::LogInfo("Set 60 FPS");
		break;
	case Keyboard::Key::F3:
		updateTime.SetFps(90);
		Logger::LogInfo("Set 90 FPS");
		break;
	case Keyboard::Key::F4:
		updateTime.SetFps(144);
		Logger::LogInfo("Set 144 FPS");
		break;
	case Keyboard::Key::F5:
		Logger::LogInfo("Set VSync");
		break;
	case Keyboard::Key::F6:
		Logger::LogInfo("Unset VSync");
		break;
	case Keyboard::Key::F7:
		updateTime.SetFps(0);
		Logger::LogInfo("Unset limit FPS");
		break;
	}
}

void MainWindow::OnWindowLostFocus() {
	//updateTime.SetFps(30);
}

void MainWindow::OnWindowGainedFocus() {
	//updateTime.SetFps(144);
}

void MainWindow::OnWindowClosed() {
	//Windower::Close();
}