#include <Engine/Window/Windower.hpp>
#include <Engine/Window/Time.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Engine/Components/MainWindow/MainWindow.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Selecter/Components/SelecterGUI.hpp>
#include <Engine/FileManager/FileManager.hpp>
#include <Windows.h>

void CreateObjects();

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {

	srand(time(NULL));
	std::ios_base::sync_with_stdio(false);
	std::locale::global(std::locale(".UTF8"));

	Logger::Init();

	Windower::Create({ 800,800 }, L"Selecter");
	Windower::SetFrameRate(0);
	MouseModule::Init();

	updateTime.SetFps(60);

	CreateObjects();
	EventController::CallComponents<Component>(GameObject::GetRoot(), true, [](std::shared_ptr<Component> comp) {comp->Start(); });
	GameObject::programStarted = true;

	while (true) {
		updateTime.Update();
		if (updateTime.NeedUpdate()) {
			updateTime.UpdateFrameTime();
			updateTime.Reset();

			Windower::Clear();
			Windower::CheckEvents();
			if (!Windower::IsOpen()) break;

			//EventController::CallComponents<Component>(GameObject::GetRoot(), true, [](std::shared_ptr<Component> comp) {comp->FixedUpdate(); });
			//EventController::CallComponents<Component>(GameObject::GetRoot(), true, [](std::shared_ptr<Component> comp) {comp->Update(); });
			//EventController::CallComponents<Component>(GameObject::GetRoot(), true, [](std::shared_ptr<Component> comp) {comp->LateUpdate(); });

			Camera::RenderAll();
			Windower::Display();
		}

		auto m = std::min(updateTime.GetSleepTime(), fixedUpdateTime.GetSleepTime());
		if (m > 2ms)
			std::this_thread::sleep_for(m - 2ms);

	}
	//GameObject::DestroyAll();

	return 0;
}


void CreateObjects() {
	SceneManager::CreateNewScene("Selecter");

	GameObject::GetRoot()->AddComponent<MainWindow>();
	GameObject::GetRoot()->AddComponent<SelecterGUI>();
}