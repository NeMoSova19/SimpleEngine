#include <Engine/Window/Windower.hpp>

#include <Engine/System/ResourceManager.hpp>
#include <Engine/System/SuperMouse.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/System/Time.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/LayoutGroup.hpp>


#include <filesystem>
#include <Editor/EditorSettings.hpp>
#include <Selecter/Components/Test.hpp>
#include <Selecter/Components/Main.hpp>

void CreateObjects();
void SettingObjects();


int main() {

	std::setlocale(0, "ru");
	std::filesystem::current_path(R"(Engine\Bin)");

	srand(time(NULL));
	Windower::Create({ 800,800 }, L"Selecter");
	SuperMouse::Init();
	Windower::AddEventCallback(sf::Event::EventType::KeyPressed, [](sf::Event e) {IEventKeyboard::CallOnKeyPress(GameObject::GetRoot(), true, e.key); });
	Windower::AddEventCallback(sf::Event::EventType::KeyReleased, [](sf::Event e) {IEventKeyboard::CallOnKeyRelease(GameObject::GetRoot(), true, e.key); });
	Windower::AddEventCallback(sf::Event::EventType::TextEntered, [](sf::Event e) {IEventKeyboard::CallOnTextEnter(GameObject::GetRoot(), true, e.text); });
	Windower::AddEventCallback(sf::Event::EventType::Resized, [](sf::Event e) {GameObject::GetRoot()->transform->SetSize({ (float)e.size.width, (float)e.size.height }, Transform::Point::LU); });
	GameObject::GetRoot()->transform->SetSize(Windower::GetSize(), Transform::Point::LU);
	EditorSettings::Init();
	Time::Init();
	CreateObjects();
	//IEventStandart::CallStart();
	SettingObjects();

	size_t cnt{ 0 };

	while (Windower::IsOpen()) {
		Windower::Clear(RGBA(80, 120, 177));
		Windower::CheckEvents();


		IEventStandart::CallUpdate();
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
	GameObject::GetRoot()->AddComponent<Image>();

	auto& go = GameObject::Create(L"Main");
	go.AddComponent<Selecter>();
}

void SettingObjects()
{
	GameObject::GetRoot()->transform->SetSize({800,800});
	GameObject::GetRoot()->transform->SetLocalPosition({ 400,400 }, Transform::Point::CC, Transform::Point::CC);
	GameObject::FindByName(L"Main")->transform->SetLocalPosition({0,0}, Transform::Point::CC, Transform::Point::CC);
}