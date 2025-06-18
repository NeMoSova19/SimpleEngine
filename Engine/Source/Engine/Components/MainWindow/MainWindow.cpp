#include <Engine/Components/MainWindow/MainWindow.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Events/WindowModule.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>
#include <Editor/Components/CommandHistory.hpp>

void MainWindow::Awake() {
	mainWindow_sub += WindowModule::onWindowClosed.Add(this, &MainWindow::OnWindowClosed);
	mainWindow_sub += WindowModule::onWindowLostFocus.Add(this, &MainWindow::OnWindowLostFocus);
	mainWindow_sub += WindowModule::onWindowGainedFocus.Add(this, &MainWindow::OnWindowGainedFocus);
	mainWindow_sub += KeyboardModule::onKeyPress.Add(this, &MainWindow::OnKeyPress);
	//mainWindow_sub += CommandHistory::onHistoryChanged.Add(this, &MainWindow::OnHistoryChanged);
}

void MainWindow::OnKeyPress(KeyData kd)
{
	switch (kd.code)
	{
	case Keyboard::Key::S:
		if (kd.control) { // CTRL + S | save
			if (!(OverViewPortGUI::physicsActive || OverViewPortGUI::pause)) {
				SceneManager::Save();
				FileObject::SaveAllFileObjects();
				//savedStep = CommandHistory::GetCurrentStep();
				//auto win = Window::allOpenedWindows.front();
				//auto title = win->GetTitle();
				//if (title.ends_with(L"*")) {
				//	win->SetTitle(title.substr(0, title.size() - 1));
				//}
				//Logger::LogWarn("Saved"); // сделать всплывающие сообщения справа снизу
			}
		}
		break;
	case Keyboard::Key::Z:
		if (kd.control && !kd.shift) { // CTRL + Z | undo
			if (!(OverViewPortGUI::physicsActive || OverViewPortGUI::pause)) {
				if (CommandHistory::CanUndo()) {
					CommandHistory::Undo();
					//Logger::LogWarn("undo"); // сделать всплывающие сообщения справа снизу
				}
			}
		}
		if (kd.control && kd.shift) { // CTRL + SHIFT + Z | redo
			if (!(OverViewPortGUI::physicsActive || OverViewPortGUI::pause)) {
				if (CommandHistory::CanRedo()) {
					CommandHistory::Redo();
					//Logger::LogWarn("redo"); // сделать всплывающие сообщения справа снизу
				}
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

//void MainWindow::OnHistoryChanged()
//{
//	auto win = Window::allOpenedWindows.front();
//	auto title = win->GetTitle();
//	
//	if (savedStep == CommandHistory::GetCurrentStep()) {
//		if (title.ends_with(L"*")) {
//			win->SetTitle(title.substr(0, title.size() - 1));
//		}
//	}
//	else {
//		if (!title.ends_with(L"*")) {
//			win->SetTitle(title + L"*");
//		}
//	}
//}

void MainWindow::OnWindowLostFocus() {
	//updateTime.SetFps(30);
}

void MainWindow::OnWindowGainedFocus() {
	//updateTime.SetFps(144);
}

void MainWindow::OnWindowClosed() {
	//Windower::Close();
}