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



// Дмитрий: GUI
#include <Editor/Components/Console.hpp>
#include <Editor/Components/AudioGUI.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Editor/Components/ProfilerGUI.hpp>
#include <Editor/Components/Statistics.hpp>
#include <Editor/Components/FileManagerGUI.hpp>
#include <Editor/Components/AllComponentsGUI.hpp>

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



void CreateObjects();


//#include <cuda_runtime.h>
// cudart.lib

// TODO:
// добавить константную строку для быстрых сравнений с помощью хеша
// Вертикальная синхронизация
// Полноэкранный режим / Окно без рамок во весь экран и т.д.
// Если зажаты клавиши клавиатуры и в этот момент переключить фокус на другое окно и отпустить кнопку, то система не принимает отпущенную клавишу
// Добавить пониженный update фпс при выходе окна из фокуса
// Генерация файлов для сериализуемых классов
// Добавить сохранения
// Вернуться к EventController когда он действительно понадобится 

// добавить для компонентов  
// [RequireComponent(typeof(CanvasRenderer))] 
// [AddComponentMenu("UI/Image", 11)]

// Logger режимы:
// * all
// * collapse last
// * collapse all




int WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd) {

	srand(time(NULL));
	std::ios_base::sync_with_stdio(false);
	std::locale::global(std::locale(".UTF8"));

	Logger::Init();
	GameObject::Init();
	Compiler::Init();

	//ResourceManager::SetProjectPath(LR"(external\local-path)");
	Windower::Create({ 800,800 }, L"SimEngine");
	Windower::SetFrameRate(0);
	MouseModule::Init();
	
	fixedUpdateTime.SetUpperLimit(false);
	updateTime.SetFps(60);
	fixedUpdateTime.SetFps(60);

	CreateObjects();
	EventController::CallComponents<Component>(GameObject::GetRoot(), true, [](std::shared_ptr<Component> comp) {comp->Start(); });
	GameObject::programStarted = true;

	//TestSoundSource();

	while (true) {
		fixedUpdateTime.Update();
		if (fixedUpdateTime.NeedUpdate()) {
			PerformanceProfiler pp("Physics");
			fixedUpdateTime.UpdateFrameTime();
			fixedUpdateTime.Reset();

			EventController::CallComponents<Component>(GameObject::GetRoot(), true, [](std::shared_ptr<Component> comp) {comp->FixedUpdate(); });
			Collider::Calculate();
		}

		updateTime.Update();
		if (updateTime.NeedUpdate()) {
			updateTime.UpdateFrameTime();
			updateTime.Reset();

			Windower::Clear();
			Windower::CheckEvents();
			if (!Windower::IsOpen()) break;

			EventController::CallComponents<Component>(GameObject::GetRoot(), true, [](std::shared_ptr<Component> comp) {comp->Update(); });
			EventController::CallComponents<Component>(GameObject::GetRoot(), true, [](std::shared_ptr<Component> comp) {comp->LateUpdate(); });

			Camera::RenderAll();
			Windower::Display();
		}

		auto m = std::min(updateTime.GetSleepTime(), fixedUpdateTime.GetSleepTime());
		if (m > 2ms)
			std::this_thread::sleep_for(m-2ms);

	}
	GameObject::DestroyAll();

	return 0;
}

void CreateObjects() {
	GameObject::GetRoot()->AddComponent<MainWindow>();
	GameObject::GetRoot()->AddComponent<Statistics>();
	GameObject::GetRoot()->AddComponent<Console>();
	GameObject::GetRoot()->AddComponent<Hierarchy>();
	GameObject::GetRoot()->AddComponent<ProfilerGUI>();
	GameObject::GetRoot()->AddComponent<FileManagerGUI>();
	GameObject::GetRoot()->AddComponent<Discord>();
	GameObject::GetRoot()->AddComponent<AllComponentsGUI>();
	//GameObject::GetRoot()->AddComponent<ParticleSystem>()->SetCount(10000);
	//GameObject::GetRoot()->AddComponent<AudioGUI>();
	
	
	//auto camera2 = GameObject::Create(L"Camera2");
	//auto cam2 = camera2->AddComponent<Camera>();
	//camera2->AddComponent<Controller2>();
	//
	//cam2->SetCameraActive(true);
	//cam2->SetSize(400, 200);
	//cam2->SetViewport(0.6f, 0.f, 0.4f, 0.2f);
	//cam2->SetBgColor({ 80,177,120 });
	//
	//auto block = GameObject::Create(L"block");
	//block->AddComponent<Image>()->SetColor(RGBA::Amber);
	//
	//auto block2 = GameObject::Create();
	//block2->AddComponent<Image>()->SetColor(HSVA(123,127,127));
	//block2->AddComponent<Button>();
	//block2->SetParent(block);
	//
	//block->transform->SetLocalPosition({ 0,0 });
	//block->transform->SetSize({ 300,300 });
	//
	//block2->transform->SetSize({ 150,150 });
	
	auto camera1 = GameObject::Create("Camera1");
	auto cam1 = camera1->AddComponent<Camera>();


	//auto sourceAudio = GameObject::Create("SourceAudio");
	//auto comp_sa = sourceAudio->AddComponent<SourceAudio>();
	//
	//auto audioListener = GameObject::Create("AudioListener");
	//auto comp_al = audioListener->AddComponent<AudioListener>();
	//audioListener->AddComponent<Controller3>();
	//comp_al->ConnectWith(comp_sa);
	//
	//camera1->SetParent(audioListener);
	//audioListener->AddComponent<Controller>();

	auto caps = GameObject::Create("Capsule");
	auto comp_caps = caps->AddComponent<Capsule>();
	comp_caps->Init({ 100, 250 });
	caps->AddComponent<ControllerWASD>();
	camera1->SetParent(caps);
	//comp_caps->isTrigger = true;

	//auto aabb1 = GameObject::Create("AABB1");
	//auto comp_aabb1 = aabb1->AddComponent<AABB>();
	//comp_aabb1->Init({ 250, 250 });

	auto aabb2 = GameObject::Create("AABB");
	auto comp_aabb2 = aabb2->AddComponent<AABB>();
	comp_aabb2->Init({ 150, 150 });
	aabb2->transform->SetGlobalPosition({ 400,0 });
	//comp_aabb2->isTrigger = true;
	aabb2->AddComponent<ControllerIJKL>();

	//auto aabb = GameObject::Create("Point");
	//auto comp_aabb = aabb->AddComponent<Point>();
	////comp_aabb->isTrigger = true;
	//aabb->AddComponent<ControllerArrow>();

	auto circle = GameObject::Create("Circle");
	auto comp_circle = circle->AddComponent<Circle>();
	comp_circle->Init(100);
	//comp_circle->isTrigger = true;
	circle->AddComponent<ControllerTFGH>();
	//camera1->SetParent(circle);

	auto line = GameObject::Create("Line");
	auto comp_line = line->AddComponent<Line>();
	comp_line->Init({-500,-500}, {1000,0});
	//comp_line->isTrigger = true;

	//auto line1 = GameObject::Create("Line2");
	//auto comp_line1 = line1->AddComponent<Line>();
	//comp_line1->Init({ -500,-550 }, { 1000,-50 });
	//comp_line1->isTrigger = true;
	
}