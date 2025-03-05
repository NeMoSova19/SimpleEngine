#if 1

// Editor/Components
#include <Editor/Components/Console.hpp>
#include <Editor/Components/AudioGUI.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Editor/Components/Statistics.hpp>
#include <Editor/Components/CompileGUI.hpp>
#include <Editor/Components/ViewportGUI.hpp>
#include <Editor/Components/ProfilerGUI.hpp>
#include <Editor/Components/InspectorGUI.hpp>
#include <Editor/Components/FileManagerGUI.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>
#include <Editor/Components/AllComponentsGUI.hpp>
// Editor/
#include <Editor/ProjectData.hpp>


// Engine/Components
#include <Engine/Components/Discord.hpp>
#include <Engine/Components/MainWindow.hpp>
#include <Engine/Components/Physics/Collider.hpp>
// Engine/System
#include <Engine/System/Time.hpp>
#include <Engine/System/Locale.hpp>
#include <Engine/System/PerformanceProfiler.hpp>
// Engine/Events
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Events/EventController.hpp>
// Engine/Window
#include <Engine/Window/Windower.hpp>
// Engine/MST
#include <Engine/MST/Compiler.hpp>



void EditorCreation();
void PostEditorCreation();


//#include <cuda_runtime.h>
// cudart.lib




/*
TODO первоочередные:
--------------------
связать программу с vs api на c#
в Transform добавить static переменную специального класса для выбора якорей, связать якори с позиционированием
доделать окошки в файловом менеджере

обновление файлового менеджера при создании/удалении папок !!!

добавить возможность изменять размер и вращать объекты в редакторе
отключить обработку или отправку событий в редакторе до старта
расширить функционал Hierarchy

Если зажаты клавиши клавиатуры и в этот момент переключить фокус на другое окно и отпустить кнопку, то система не принимает отпущенную клавишу
-> Сделать отпускание клавиш при потере фокуса окна

Добавить макросы (компиляция для редактора = SimpleEditor)
#ifdef SIMPLE_EDITOR
#endif

Попытаться сделать чтобы рамка выделенного объекта и доп отрисовки не вылазили за Viewport

TODO второстепенные:
--------------------
добавить базовые классы для сериализации (ADDBASE(__base__))
добавить параметры для полей: inspector invisible
компиляция ядра в .lib файл и его линковка в остальных "проектах"

добавить константную строку для быстрых сравнений с помощью хеша
Вертикальная синхронизация
Полноэкранный режим / Окно без рамок во весь экран и т.д.
Добавить пониженный update фпс при выходе окна из фокуса
Генерация файлов для сериализуемых классов
Вернуться к EventController чтобы расписать все методы и навести порядок

Logger режимы:
* all
* collapse last
* collapse all

доделать клавиши мыши ???

добавить для компонентов
[RequireComponent(typeof(CanvasRenderer))]
[AddComponentMenu("UI/Image", 11)]
*/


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
			auto ep = fs::path(args[0]);
			if (ep.is_relative()) {
				ResourceManager::EnginePath = fs::current_path();
			}
			else {
				ResourceManager::EnginePath = fs::path(args[0]).parent_path();
			}
			ResourceManager::SetProjectPath(fs::path(args[1]).parent_path());
			Logger::Init();
			Compiler::Init();
			ResourceManager::DirectoryWatcherInit();
			EditorCreation();
			projectData.LoadProject(args[1]);
			PostEditorCreation();
		}
		else {
			system("start Selecter.exe");
			return -1;
		}
	}

	Logger::LogInfo("Путь до движка: {}", ResourceManager::EnginePath.string());
	Logger::LogInfo("Путь до проекта: {}", fs::current_path().string());
	
	Windower::Create({ 800,800 }, L"SimEngine");
	Windower::SetFrameRate(0);
	MouseModule::Init();
	
	fixedUpdateTime.SetUpperLimit(false);
	updateTime.SetFps(60);
	fixedUpdateTime.SetFps(60);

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
			{
				PerformanceProfiler pp("Events");
				Windower::CheckEvents();
			}
			if (!Windower::IsOpen()) break;

			{
				PerformanceProfiler pp("Updates");
				EventController::CallAllComponents<Component>([](std::shared_ptr<Component> comp) {comp->Update(); });
			}
			{
				PerformanceProfiler pp("LateUpdates");
				EventController::CallAllComponents<Component>([](std::shared_ptr<Component> comp) {comp->LateUpdate(); });
			}
			
			{
				Camera::RenderAll();
			}
			{
				PerformanceProfiler pp("Display");
				Windower::Display();
			}
		}

		auto m = std::min(updateTime.GetSleepTime(), fixedUpdateTime.GetSleepTime());
		if (m > 2ms)
			std::this_thread::sleep_for(m-2ms);

	}
	//GameObject::DestroyAll();
	return 0;
}

void EditorCreation() {
	Logger::SetLogLevel(Logger::LogLevel::Info);
	SceneManager::CreateNewScene("Editor", true);
	
	auto inst = GameObject::Create("EditorInstance");
	inst->AddComponent<Console>();
	inst->AddComponent<Discord>();
	inst->AddComponent<Hierarchy>();
	inst->AddComponent<CompileGUI>();
	inst->AddComponent<Statistics>();
	inst->AddComponent<MainWindow>();
	inst->AddComponent<ViewportGUI>();
	inst->AddComponent<ProfilerGUI>();
	inst->AddComponent<InspectorGUI>();
	inst->AddComponent<FileManagerGUI>();
	inst->AddComponent<OverViewPortGUI>();
	inst->AddComponent<AllComponentsGUI>();

	auto camera = GameObject::Create("EditorCamera");
	auto cam = camera->AddComponent<Camera>();
	cam->SetGridVisible();
	cam->SetBgColor(RGBA(56, 56, 56, 255));
}

void PostEditorCreation() {
	if (SceneManager::GetScenes().size() == 1)
	{
		SceneManager::CreateNewScene();
		auto cam = GameObject::Create("Camera");
		cam->AddComponent<Camera>();
	}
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
	//GameObject::DestroyAll();

	return 0;
}


void CreateObjects() {
	SceneManager::CreateNewScene("Selecter");

	GameObject::GetRoot()->AddComponent<MainWindow>();
	GameObject::GetRoot()->AddComponent<SelecterGUI>();
}

#endif