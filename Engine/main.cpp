// Editor/Components
#include <Editor/Components/Console.hpp>
//#include <Editor/Components/AudioGUI.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Editor/Components/Statistics.hpp>
#include <Editor/Components/CompileGUI.hpp>
#include <Editor/Components/MainWindow.hpp>
#include <Editor/Components/ViewportGUI.hpp>
#include <Editor/Components/ProfilerGUI.hpp>
#include <Editor/Components/InspectorGUI.hpp>
#include <Editor/Components/FileManagerGUI.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>
#include <Editor/Components/AllComponentsGUI.hpp>
// Editor/

#include <Engine/Scene/ProjectData.hpp>
#include <Engine/Core/ITransform.hpp>
// Engine/Components
//#include <Engine/Components/Discord/Discord.hpp>
#include <Engine/Components/Physics/Collider.hpp>
//#include <Engine/Components/Video/Video.hpp>
// Engine/System
#include <Engine/Window/Time.hpp>
#include <Engine/Localization/Locale.hpp>
#include <Engine/Debug/PerformanceProfiler.hpp>
// Engine/Events
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Events/EventController.hpp>
// Engine/Window
#include <Engine/Window/Window.hpp>
// Engine/MST
//#include <Engine/Serialization/Compiler.hpp>
#include <Engine/Components/Camera/Camera.hpp>
#include <Engine/Core/Color.hpp>
#include <Engine/Scene/SceneManager.hpp>
#include <Editor/Components/EditorCamera.hpp>
#include <Statistics/Proc_Info.hpp>
#include <Engine/Components/3D/Light.hpp>
#include <ImGui/ImGUI.hpp>


void EditorCreation();
void PostEditorCreation();


//#include <cuda_runtime.h>
// cudart.lib

//#include <Engine/Input/DualSense.hpp>
//#include <DualSenseWindows/Device.hpp>
//#include <DualSenseWindows/DSW_Api.h>
//#include <DualSenseWindows/DS5State.h>
//#include <DualSenseWindows/IO.h>
//#include <Engine/Input/DualSense.hpp>

/*
TODO первоочередные:
--------------------
сделать моментальную паузу при запуске
на паузе сделать перемещение на кадр вперед (можно задать количество кадров)
зажатие кнопки скипа 

Вынести папку VisualStudio из Editor на папку выше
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



std::shared_ptr<Window> windowPtr;

inline std::ios_base& __CLRCALL_OR_CDECL bin(std::ios_base& _Iosbase) { // set basefield to hex
	_Iosbase.setf(std::ios_base::binary, std::ios_base::basefield);
	return _Iosbase;
}

//int wmain(int argc, wchar_t* argv[]) {
int WinMain() {
	{
		PerformanceProfiler pp("StartTime"); // 325ms
		
		srand(time(NULL));
		std::ios_base::sync_with_stdio(false);
		Locale::SetGlobalLocale(Locale::utf8);
		Locale::SetGlobalLocale(Locale::standart, std::locale::numeric);

		auto& args = Proc_Info::WArgs();
		//args.push_back(LR"(Projects\test\test.proj)");
		//args.push_back(LR"(Projects\test1\test.proj)");
		//args.push_back(LR"(external\local-path\test.proj)");

		if (args.size() < 2) {
			//system("start Selecter.exe");
			return -1;
		}

		auto ep = fs::path(args[0]);
		if (ep.is_relative()) {
			ResourceManager::EnginePath = fs::current_path();
		}
		else {
			ResourceManager::EnginePath = fs::path(args[0]).parent_path();
		}

		ResourceManager::SetProjectPath(fs::path(args[1]).parent_path());
		
		windowPtr = Window::Create({ 1280,720 }, L"Simple Engine", WindowStyle::_OVERLAPPEDWINDOW | WindowStyle::_VISIBLE);
		
		MouseModule::Init();
		Light::InitLightingSystem();
		Draft::InitFrameMap();

		EditorCreation();


		projectData.LoadProject(args[1]);


		PostEditorCreation();
		

		//Logger::LogDbg("Путь до движка: {}", ResourceManager::EnginePath.string());
		//Logger::LogDbg("Путь до проекта: {}", fs::current_path().string());


		
		fixedUpdateTime.SetUpperLimit(false);
		updateTime.SetFps(90);
		fixedUpdateTime.SetFps(60);
		

		
		EventController::CallAllComponents<Component>([](std::shared_ptr<Component> comp) {comp->Start(); });
		GameObject::programStarted = true;
		

		windowPtr->Maximize();
			
		auto mainMonitor = MonitorMode::GetPrimary();
		auto videoModes = VideoMode::GetAllAvailable(mainMonitor);
		mainMonitor.SetDisplayResolution(videoModes[0], *videoModes[0].refreshRate.rbegin());

		//window.FullScreen();
		//windowPtr->Maximize();
	}

	DualSenseManager::Init();
	windowPtr->MakeCurrent();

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

			windowPtr->Clear(RGBA::Black);
			{
				PerformanceProfiler pp("Events");
				//Logger::LogWarn("StartFrame");
				windowPtr->CheckEvents();
			}

			if (!windowPtr->IsOpen()) break;

			{
				PerformanceProfiler pp("Updates");
				EventController::CallAllComponents<Component>([](std::shared_ptr<Component> comp) {comp->Update(); });
			}
			{
				PerformanceProfiler pp("LateUpdates");
				EventController::CallAllComponents<Component>([](std::shared_ptr<Component> comp) {comp->LateUpdate(); });
			}

			{
				CameraBase::RenderAll();
				//Camera::RenderAll();
				ImGui::DrawImGui();
			}
			{
				PerformanceProfiler pp("Display");
				windowPtr->Display();
			}
		}

		auto m = std::min(updateTime.GetSleepTime(), fixedUpdateTime.GetSleepTime());
		if (m > 2ms)
			std::this_thread::sleep_for(m - 2ms);

	}

	//mainMonitor.ResetDisplayResolution();
	SceneManager::DeleteAll();
	Light::ShutdownLightingSystem();
	return 0;
}

//#include <Engine/Components/Test.hpp>

void EditorCreation() {
	Logger::SetLogLevel(Logger::LogLevel::Info);
	SceneManager::CreateNewScene("Editor", true);

	auto inst = GameObject::Create("EditorInstance");
	inst->transform->SetSize3D(0);
	//inst->AddComponent<Test>();
	inst->AddComponent<Console>();
	//inst->AddComponent<Discord>();
	inst->AddComponent<Hierarchy>();
	inst->AddComponent<CompileGUI>();
	inst->AddComponent<Statistics>();
	inst->AddComponent<MainWindow>();
	inst->AddComponent<ProfilerGUI>();
	inst->AddComponent<InspectorGUI>();
	inst->AddComponent<FileManagerGUI>();
	inst->AddComponent<OverViewPortGUI>();
	//inst->AddComponent<AllComponentsGUI>();

	//inst->AddComponent<ViewportGUI>();

	auto camera = GameObject::Create("EditorCamera");
	camera->transform->SetSize3D(0);
	auto cam = camera->AddComponent<EditorCamera>();
	cam->SetGridVisible();
	//cam->SetBgColor(RGBA(0.27451f, 0.39216f, 0.64f, 1.0f));
	cam->SetHeight(windowPtr->GetSize().y);
}

void PostEditorCreation() {
	if (SceneManager::GetScenes().size() == 1)
	{
		SceneManager::CreateNewScene();
		//auto cam = GameObject::Create("Camera");
		//cam->AddComponent<Camera>();
	}
}