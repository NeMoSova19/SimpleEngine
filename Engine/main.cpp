#include <Engine/Window/Windower.hpp>

#include <Engine/System/ResourceManager.hpp>
#include <Engine/System/SuperMouse.hpp>
#include <Engine/System/Time.hpp>

#include <Engine/Components/UI/LayoutGroup.hpp>
#include <Engine/Components/UI/InputField.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/UI/DropDown.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Scroll.hpp>
#include <Engine/Components/UI/Toggle.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/UI/Slider.hpp>
#include <Engine/Components/UI/Text.hpp>
#include <Engine/Components/UI/Mask.hpp>
#include <Engine/Components/Main.hpp>
#include <Engine/MST/Compiler.hpp>
//#include <Engine/Components/Test.hpp>


#include <filesystem>

void CreateObjects();
void SettingObjects();


//#include <cuda_runtime.h>
// cudart.lib

// вызывать все события для стандартных компонентов можно! А для ДПК (DLC) только особенные и то с проверками
// try catch
// переподключение DLC компонентов есть

int main(int argc, char* argv[]) {

	Compiler::SetProject("Projects/Project1", { "Engine/Includes" }, { "Engine/Lib", "Engine/Lib/sfml-libs" }, { "Bridge.lib" });

	Logger::LogInfo("File Update");
	
	if (Compiler::CreateReflection())
	{
		Logger::LogErr("Create Reflection failed");
		return -1;
	}


	std::setlocale(0, "ru");
	std::filesystem::current_path(R"(Engine\Bin)");

	srand(time(NULL));

	Windower::Create({ 1600,800 }, L"Visualizer");
	SuperMouse::Init();
	Windower::AddEventCallback(sf::Event::EventType::KeyPressed, [](sf::Event e) {IEventKeyboard::CallOnKeyPress(GameObject::GetRoot(), true, e.key); });
	Windower::AddEventCallback(sf::Event::EventType::KeyReleased, [](sf::Event e) {IEventKeyboard::CallOnKeyRelease(GameObject::GetRoot(), true, e.key); });
	Windower::AddEventCallback(sf::Event::EventType::TextEntered, [](sf::Event e) {IEventKeyboard::CallOnTextEnter(GameObject::GetRoot(), true, e.text); });
	Windower::AddEventCallback(sf::Event::EventType::Resized, [](sf::Event e) {GameObject::GetRoot()->transform->SetSize({ (float)e.size.width, (float)e.size.height }, Transform::Point::LU); });
	GameObject::GetRoot()->transform->SetSize(Windower::GetSize(), Transform::Point::LU);
	Time::Init();
	CreateObjects();
	SettingObjects();
	IEventStandart::CallStart();

	size_t cnt{ 0 };

	while (Windower::IsOpen()) {
		Windower::Clear(RGBA(80, 120, 177));
		Windower::CheckEvents();

		static auto vp = GameObject::FindByName(L"GameWindow");
		IEventStandart::CallUpdate();
		IEventStandart::CallDraw();
		IEventStandart::CallOnDrawEditor(vp);

		if (cnt % 60 == 0) {
			IEventStandart::CallFixedUpdate1FPS();
		}
		if (cnt % 30 == 0) {
			IEventStandart::CallFixedUpdate2FPS();
		}
		if (cnt % 6 == 0) {
			IEventStandart::CallFixedUpdate10FPS();
		}
		if (cnt % 4 == 0) {
			IEventStandart::CallFixedUpdate15FPS();
		}
		if (cnt % 2 == 0) {
			IEventStandart::CallFixedUpdate30FPS();
		}

		Windower::Display();

		Time::Update();
		cnt++;
	}
	Windower::Close();
	return 0;
}


void CreateObjects() {
	GameObject::GetRoot()->AddComponent<Main>();

	GameObject& GameWindow = GameObject::Create(L"GameWindow");
	GameWindow.AddComponent<Image>();
	GameWindow.AddComponent<Mask>();

	GameObject& right_bar = GameObject::Create(L"RightBar");
	//right_bar.AddComponent<RightBarConstructor>();

	GameObject& left_bar = GameObject::Create(L"LeftBar");
	//left_bar.AddComponent<LeftBarConstructor>();
	left_bar.AddComponent<Image>();

	GameObject& bottom_bar = GameObject::Create(L"BottomBar");
	//bottom_bar.AddComponent<Explorer>();

	GameObject& bottom_bar_btn1 = GameObject::Create(L"BottomBarBtn1");
	bottom_bar.AddComponent<Image>();
	bottom_bar_btn1.AddComponent<Image>();
	bottom_bar_btn1.AddComponent<Button>();
	bottom_bar_btn1.SetParent(bottom_bar);

	//GameObject& dd = GameObject::Create(L"DD");
	//dd.AddComponent<DropDown>();
	//dd.SetParent(GameWindow);
}

void SettingObjects()
{
	GameObject::FindByName(L"GameWindow")->transform->SetSize({ 200,400 });
	GameObject::FindByName(L"GameWindow")->transform->SetLocalPosition({ 200,0 }, Transform::Point::LU, Transform::Point::LU);
	GameObject::FindByName(L"GameWindow")->transform->SetAnchor(0, 0, 1, 1);
	GameObject::FindByName(L"GameWindow")->GetComponent<Image>()->SetColor(RGBA::White);

	GameObject::FindByName(L"RightBar")->transform->SetSize({ 400,800 });
	GameObject::FindByName(L"RightBar")->transform->SetLocalPosition({ 0,0 }, Transform::Point::RU, Transform::Point::RU);
	GameObject::FindByName(L"RightBar")->transform->SetAnchor(1, 0, 1, 1);

	GameObject::FindByName(L"LeftBar")->transform->SetSize({ 200,400 });
	GameObject::FindByName(L"LeftBar")->transform->SetLocalPosition({ 0,0 }, Transform::Point::LU, Transform::Point::LU);
	GameObject::FindByName(L"LeftBar")->transform->SetAnchor(0, 0, 0, 1);
	GameObject::FindByName(L"LeftBar")->GetComponent<Image>()->SetColor(RGBA::Cyan);

	GameObject::FindByName(L"BottomBar")->transform->SetSize({ 400,400 });
	GameObject::FindByName(L"BottomBar")->transform->SetLocalPosition({ 0,0 }, Transform::Point::LD, Transform::Point::LD);
	GameObject::FindByName(L"BottomBar")->transform->SetAnchor(0, 1, 1, 1);

	//GameObject::FindByName(L"DD")->transform->SetLocalPosition({ 0,0 });
	//GameObject::FindByName(L"DD")->transform->SetSize({ 200,30 });
	//GameObject::FindByName(L"DD")->GetComponent<DropDown>()->Create({"a","b","c","d","e","f"});

	GameObject::FindByName(L"BottomBarBtn1")->transform->SetLocalPosition({ -150,0 });
	GameObject::FindByName(L"BottomBarBtn1")->transform->SetSize({ 200,70 });
	//GameObject::FindByName(L"BottomBarBtn1")->GetComponent<Button>()->SetCallbackOnPress(
	//	[](Button*, MouseButton) {
	//
	//		GameObject::FindByName(L"RightBar")->GetComponent<RightBarConstructor>()->Clear();
	//
	//		Saver::Save();
	//
	//		GameObject::FindByName(L"GameWindow")->DeleteChildrens();
	//
	//
	//		Saver::Load();
	//
	//	}
	//);
}

//#include <chaiscript/chaiscript.hpp>
//struct TT {
//	int _id{ 0 };
//};
//
//void main2() {
//	chaiscript::ChaiScript chai;
//	TT tt;
//	chai.eval_file("Engine/Bin/Scripts/script1.chai");
//	chai.add_global(chaiscript::var(std::ref(tt)), "test");
//	chai.add(chaiscript::fun(&TT::_id), "_id");
//	auto start = chai.eval<std::function<void()>>("Start");
//	start();
//	std::cout << tt._id;
//}

//void RecursivePath(std::wstring path) {
//	for (auto& u : std::filesystem::directory_iterator(path)) {
//		std::wcout << u.path() << '\n';
//		if (u.is_directory())
//			RecursivePath(u.path());
//	}
//}
//
//void main3() {
//	//std::filesystem::current_path(R"(Engine\Bin)");
//	std::wstring wd = std::filesystem::current_path();
//	RecursivePath(wd);
//	std::wcout << wd << '\n';
//}
//
//void main4() {
//	system("start Visualizer.exe");
//}