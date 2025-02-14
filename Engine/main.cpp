#if 1
#include <Engine/Window/Windower.hpp>

#include <Engine/System/PerformanceProfiler.hpp>
#include <Engine/System/ResourceManager.hpp>
#include <Engine/System/GameObject.hpp>
#include <Engine/System/Time.hpp>

#include <Engine/Components/UI/LayoutGroup.hpp>
#include <Engine/Components/UI/InputField.hpp>
#include <Engine/Components/MainWindow.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/UI/DropDown.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Scroll.hpp>
#include <Engine/Components/UI/Toggle.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/UI/Slider.hpp>
#include <Engine/Components/UI/UIText.hpp>
#include <Engine/Components/UI/Mask.hpp>
#include <Engine/Components/Camera.hpp>
#include <Engine/Components/Controller.hpp>
#include <Engine/Components/Discord.hpp>
//#include <Engine/Components/Test.hpp>
#include <Engine/MST/Compiler.hpp>

#include <Engine/Events/EventController.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Components/Particles/ParticleSystem.hpp>
#include <numbers>
#include <ImGUI/imgui.h>
#include <Engine/System/SceneManager.hpp>
#include <Editor/ProjectData.hpp>


// Дмитрий: GUI
#include <Editor/Components/Console.hpp>
#include <Editor/Components/AudioGUI.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Editor/Components/ProfilerGUI.hpp>
#include <Editor/Components/Statistics.hpp>
#include <Editor/Components/FileManagerGUI.hpp>
#include <Editor/Components/AllComponentsGUI.hpp>
#include <Editor/Components/InspectorGUI.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>

// Даниил: аудио
#include <Engine/Components/Audio/SoundSource.hpp>
#include <Engine/Components/Audio/MusicSource.hpp>


// Степан: физика
#include <Engine/Components/Physics/Intersections.hpp>
#include <Engine/Components/Physics/AABB.hpp>
#include <Engine/Components/Physics/Circle.hpp>
#include <Engine/Components/Physics/Capsule.hpp>
#include <Engine/Components/Physics/Line.hpp>
#include <Engine/Components/Physics/RigidBody.hpp>
#include <Engine/Components/Physics/Point.hpp>
#include <Engine/System/Locale.hpp>



void CreateEditor();
void CreateObjects();
void Logics();
void EditorCreation();


//#include <cuda_runtime.h>
// cudart.lib

// TODO:
// добавить константную строку для быстрых сравнений с помощью хеша
// Вертикальная синхронизация
// Полноэкранный режим / Окно без рамок во весь экран и т.д.
// Если зажаты клавиши клавиатуры и в этот момент переключить фокус на другое окно и отпустить кнопку, то система не принимает отпущенную клавишу
// Добавить пониженный update фпс при выходе окна из фокуса
// Генерация файлов для сериализуемых классов
// Вернуться к EventController когда он действительно понадобится 

// добавить для компонентов  
// [RequireComponent(typeof(CanvasRenderer))] 
// [AddComponentMenu("UI/Image", 11)]

// Logger режимы:
// * all
// * collapse last
// * collapse all

// доделать клавиши мыши


// понять где падает производительность
// добавить профилировщик памяти
// добавить параметры для полей: inspector invisible
// проверить правильно ли GameObject считает количество дочерних объектов GameObject::childrenCount
// добавить базовые классы для сериализации (ADDBASE(__base__))
// сделать чтобы все руты у сцен имели 1 общий рут (Главный рут) для использования перебора всех пар объектов со всех сцен
// добавить .hpp файл с заготовками для инспектора
// улучшить инспектор
// доделать Hierarchy
// компиляция ядра в .lib файл и его линковка в остальных "проектах"



std::vector<std::wstring> GetArgs(LPSTR lpCmdLine) 
{
	int argc;
	LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &argc);

	std::vector<std::wstring> args(argc);

	// Выводим аргументы командной строки
	std::wcout << L"Count args: " << argc << std::endl;
	for (int i = 0; i < argc; ++i) {
		std::wcout << L"Arg [" << i << "]: " << argv[i] << std::endl;
		args[i] = argv[i];
	}

	// Освобождаем память, выделенную функцией CommandLineToArgvW
	LocalFree(argv);

	return args;
}

int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {

	srand(time(NULL));
	std::ios_base::sync_with_stdio(false);
	Locale::SetGlobalLocale(Locale::utf8);
	Locale::SetGlobalLocale(Locale::standart, std::locale::numeric);

	{
		auto args = GetArgs(lpCmdLine);
		if (args.size() == 2) {
			ResourceManager::SetProjectPath(fs::path(args[1]).parent_path());
			Logger::Init();
			Compiler::Init();
			ResourceManager::DirectoryWatcherInit();
			EditorCreation();
			projectData.LoadProject(args[1]);
		}
		else {
			ResourceManager::SetProjectPath(fs::path(args[0]).parent_path());
			Logger::Init();
			Compiler::Init();
			ResourceManager::DirectoryWatcherInit();
			Logger::LogErr("Вы работаете не в проекте!");
		}
	}
	
	Windower::Create({ 800,800 }, L"SimEngine");
	Windower::SetFrameRate(0);
	MouseModule::Init();
	
	fixedUpdateTime.SetUpperLimit(false);
	updateTime.SetFps(60);
	fixedUpdateTime.SetFps(60);

	Logics();

	EventController::CallAllComponents<Component>([](std::shared_ptr<Component> comp) {comp->Start(); });
	GameObject::programStarted = true;

	Windower::Maximize();
	

	while (true) {
		fixedUpdateTime.Update();
		if (fixedUpdateTime.NeedUpdate()) {
			PerformanceProfiler pp("Physics");
			fixedUpdateTime.UpdateFrameTime();
			fixedUpdateTime.Reset();

			if (OverViewPortGUI::physicsActive) {
				EventController::CallAllComponents<Component>([](std::shared_ptr<Component> comp) {comp->FixedUpdate(); });
				Collider::Calculate();
			}
		}

		updateTime.Update();
		if (updateTime.NeedUpdate()) {
			updateTime.UpdateFrameTime();
			updateTime.Reset();

			Windower::Clear();
			Windower::CheckEvents();
			if (!Windower::IsOpen()) break;

			EventController::CallAllComponents<Component>([](std::shared_ptr<Component> comp) {comp->Update(); });
			EventController::CallAllComponents<Component>([](std::shared_ptr<Component> comp) {comp->LateUpdate(); });
			
			Camera::RenderAll();
			{
				ImGui::Begin("GameWindow");
				{
					auto tex = (ImTextureID)Windower::GetViewPort().getTexture().getNativeHandle();
					ImGui::BeginChild("GameRender");
					
					ImVec2 wsize = ImGui::GetWindowSize();
					auto sceneSize = Windower::GetViewPort().getSize();
					ImGui::Image(tex, wsize, ImVec2(0, 1), ImVec2(1, 0));
					
					if (sceneSize.x != wsize.x || sceneSize.y != wsize.y) {
						if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
							Windower::GetViewPort().create(wsize.x, wsize.y);
					}
					ImGui::EndChild();
				}
				ImGui::End();
			}
			Windower::Display();
		}

		auto m = std::min(updateTime.GetSleepTime(), fixedUpdateTime.GetSleepTime());
		if (m > 2ms)
			std::this_thread::sleep_for(m-2ms);

	}
	GameObject::DestroyAll();

	return 0;
}

void EditorCreation() {
	Logger::SetLogLevel(Logger::LogLevel::Info);
	SceneManager::CreateNewScene("Editor", true);
	
	auto inst = GameObject::Create("EditorInstance");
	inst->AddComponent<MainWindow>();
	inst->AddComponent<Statistics>();
	inst->AddComponent<Console>();
	inst->AddComponent<Hierarchy>();
	inst->AddComponent<ProfilerGUI>();
	inst->AddComponent<FileManagerGUI>();
	inst->AddComponent<Discord>();
	inst->AddComponent<AllComponentsGUI>();
	inst->AddComponent<InspectorGUI>();
	inst->AddComponent<OverViewPortGUI>();

	auto camera = GameObject::Create("EditorCamera");
	auto cam = camera->AddComponent<Camera>();
	cam->SetGridVisible();
}

void Logics() {
	//GameObject::FindByName("Camera")->GetComponent<Camera>()->target = GameObject::FindByName("Image");

	//GameObject::FindByName("Listener")->GetComponent<AudioListener>()->ConnectWith(GameObject::FindByName("Audio")->GetComponent<SourceAudio>());
}




#else




#include <Engine/Window/Windower.hpp>
#include <Engine/System/Time.hpp>
#include <Engine/System/SceneManager.hpp>
#include <Engine/Components/MainWindow.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Selecter/Components/SelecterGUI.hpp>
#include <Engine/FileManager/ResourceManager.hpp>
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
	GameObject::DestroyAll();

	return 0;
}


void CreateObjects() {
	SceneManager::CreateNewScene("Selecter");

	GameObject::GetRoot()->AddComponent<MainWindow>();
	GameObject::GetRoot()->AddComponent<SelecterGUI>();
}

#endif