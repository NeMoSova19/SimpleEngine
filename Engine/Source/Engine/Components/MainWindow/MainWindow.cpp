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
				SceneManager::Save();
				FileObject::SaveAllFileObjects();
				Logger::LogWarn("Saved");
			}
		}
		break;
	case Keyboard::Key::F1:
		updateTime.SetFps(30);
		break;
	case Keyboard::Key::F2:
		updateTime.SetFps(60);
		break;
	case Keyboard::Key::F3:
		updateTime.SetFps(90);
		break;
	case Keyboard::Key::F4:
		updateTime.SetFps(144);
		break;
	case Keyboard::Key::F5:
		updateTime.SetFps(0);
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