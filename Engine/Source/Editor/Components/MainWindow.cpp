#include <Editor/Components/MainWindow.hpp>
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
	mainWindow_sub += DualSenseManager::onButtonPress.Add(this, &MainWindow::OnControllerButtonPress);
	mainWindow_sub += DualSenseManager::onStick.Add(this, &MainWindow::OnStick);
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
	{
		auto cam = EditorCamera::GetActiveCamera();
		auto ec = std::dynamic_pointer_cast<EditorCamera>(cam);
		if (ec) {
			if (kd.control) {
				ec->TurnOnOrthographic();
			}
			else {
				ec->TurnOn2d();
			}
		}

	}
		break;
	case Keyboard::Key::F9:
	{
		auto cam = EditorCamera::GetActiveCamera();
		auto ec = std::dynamic_pointer_cast<EditorCamera>(cam);
		if (ec) {
			if (kd.control) {
				ec->TurnOnPerspective();
			}
			else {
				ec->TurnOn3d();
			}
		}
	}
		break;
	}
}

void MainWindow::OnControllerButtonPress(DualSenseManager::ButtonData bd)
{
	//switch (bd.button)
	//{
	//case DualSenseButton::DPAD_LEFT:
	//	std::cout << "DPAD_LEFT\n";
	//	break;
	//case DualSenseButton::DPAD_DOWN:
	//	std::cout << "DPAD_DOWN\n";
	//	break;
	//case DualSenseButton::DPAD_RIGHT:
	//	std::cout << "DPAD_RIGHT\n";
	//	break;
	//case DualSenseButton::DPAD_UP:
	//	std::cout << "DPAD_UP\n";
	//	break;
	//case DualSenseButton::SQUARE:
	//	std::cout << "SQUARE\n";
	//	break;
	//case DualSenseButton::CROSS:
	//	std::cout << "CROSS\n";
	//	break;
	//case DualSenseButton::CIRCLE:
	//	std::cout << "CIRCLE\n";
	//	break;
	//case DualSenseButton::TRIANGLE:
	//	std::cout << "TRIANGLE\n";
	//	break;
	//case DualSenseButton::LEFT_BUMPER:
	//	std::cout << "LEFT_BUMPER\n";
	//	break;
	//case DualSenseButton::RIGHT_BUMPER:
	//	std::cout << "RIGHT_BUMPER\n";
	//	break;
	//case DualSenseButton::LEFT_TRIGGER:
	//	std::cout << "LEFT_TRIGGER\n";
	//	break;
	//case DualSenseButton::RIGHT_TRIGGER:
	//	std::cout << "RIGHT_TRIGGER\n";
	//	break;
	//case DualSenseButton::SELECT:
	//	std::cout << "SELECT\n";
	//	break;
	//case DualSenseButton::MENU:
	//	std::cout << "MENU\n";
	//	break;
	//case DualSenseButton::LEFT_STICK:
	//	std::cout << "LEFT_STICK\n";
	//	break;
	//case DualSenseButton::RIGHT_STICK:
	//	std::cout << "RIGHT_STICK\n";
	//	break;
	//case DualSenseButton::PLAYSTATION_LOGO:
	//	std::cout << "PLAYSTATION_LOGO\n";
	//	break;
	//case DualSenseButton::PAD_BUTTON:
	//	std::cout << "PAD_BUTTON\n";
	//	break;
	//case DualSenseButton::MIC_BUTTON:
	//	std::cout << "MIC_BUTTON\n";
	//	break;
	//}
}

void MainWindow::OnStick(DualSenseManager::StickData sd)
{
	//std::cout << (int)sd.side << ' ' << sd.x << ' ' << sd.y << '\n';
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