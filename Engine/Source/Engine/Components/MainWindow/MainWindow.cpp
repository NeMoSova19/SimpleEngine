#include <Engine/Components/MainWindow/MainWindow.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Engine/Debug/Logger.hpp>
#include <Engine/Events/WindowModule.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>
#include <Editor/Components/CommandHistory.hpp>
#include <Editor/Components/EditorCamera.hpp>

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
			}
		}
		break;
	case Keyboard::Key::Z:
		if (kd.control) { // CTRL
			if (!kd.shift) { // CTRL + Z | undo
				if (!(OverViewPortGUI::physicsActive || OverViewPortGUI::pause)) {
					if (CommandHistory::CanUndo()) {
						CommandHistory::Undo();
					}
				}
			}
			else { // CTRL + SHIFT + Z | redo
				if (!(OverViewPortGUI::physicsActive || OverViewPortGUI::pause)) {
					if (CommandHistory::CanRedo()) {
						CommandHistory::Redo();
					}
				}
			}
		}
		break;
	case Keyboard::Key::Left:
		if (kd.control) { // CTRL + <- | undo
			if (!(OverViewPortGUI::physicsActive || OverViewPortGUI::pause)) {
				if (CommandHistory::CanUndo()) {
					CommandHistory::Undo();
				}
			}
		}
		break;
	case Keyboard::Key::Right:
		if (kd.control) { // CTRL + -> | redo
			if (!(OverViewPortGUI::physicsActive || OverViewPortGUI::pause)) {
				if (CommandHistory::CanRedo()) {
					CommandHistory::Redo();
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
	case Keyboard::Key::F8:
		EditorCamera::GetActiveCamera()->TurnOn2d();
		break;
	case Keyboard::Key::F9:
		EditorCamera::GetActiveCamera()->TurnOn3d();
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