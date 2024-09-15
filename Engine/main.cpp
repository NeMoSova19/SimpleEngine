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
#include <Engine/Components/OnCloseWindow.hpp>
#include <Engine/MST/Compiler.hpp>
//#include <Engine/Components/Test.hpp>

#include <filesystem>

void CreateObjects();
void SettingObjects();


//#include <cuda_runtime.h>
// cudart.lib

int main(int argc, char* argv[]) {

	std::setlocale(0, "ru");

	srand(time(NULL));

	Windower::Create({ 800,800 }, L"Visualizer");
	SuperMouse::Init();
	Windower::AddEventCallback(sf::Event::EventType::KeyPressed, [](sf::Event e) {IEventKeyboard::CallOnKeyPress(GameObject::GetRoot(), true, e.key); });
	Windower::AddEventCallback(sf::Event::EventType::KeyReleased, [](sf::Event e) {IEventKeyboard::CallOnKeyRelease(GameObject::GetRoot(), true, e.key); });
	Windower::AddEventCallback(sf::Event::EventType::TextEntered, [](sf::Event e) {IEventKeyboard::CallOnTextEnter(GameObject::GetRoot(), true, e.text); });
	Windower::AddEventCallback(sf::Event::EventType::Resized, [](sf::Event e) {GameObject::GetRoot()->transform->SetSize({ (float)e.size.width, (float)e.size.height }, Transform::Point::LU); });
	GameObject::GetRoot()->transform->SetSize(Windower::GetSize(), Transform::Point::LU);
	Time::Init();
	CreateObjects();
	SettingObjects();
	IEventStandard::CallStart();

	//Windower::SetSize({ 1800, 800 });
	//Windower::Centered();

	size_t cnt{ 0 };

	while (Windower::IsOpen()) {
		Windower::Clear(RGBA(80, 120, 177));
		Windower::CheckEvents();

		static auto vp = GameObject::FindByName(L"GameWindow");
		IEventStandard::CallUpdate();
		IEventStandard::CallDraw();
		//IEventStandard::CallOnDrawEditor(vp);

		if (cnt % 60 == 0) {
			IEventStandard::CallFixedUpdate1FPS();
		}
		if (cnt % 30 == 0) {
			IEventStandard::CallFixedUpdate2FPS();
		}
		if (cnt % 6 == 0) {
			IEventStandard::CallFixedUpdate10FPS();
		}
		if (cnt % 4 == 0) {
			IEventStandard::CallFixedUpdate15FPS();
		}
		if (cnt % 2 == 0) {
			IEventStandard::CallFixedUpdate30FPS();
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

	GameObject& block = GameObject::Create(L"block");
	block.AddComponent<Image>()->SetColor(RGBA::Amber);

	block.transform->SetLocalPosition({ 0,0 });
	block.transform->SetSize({ 300,300 });
	
}

void SettingObjects()
{

}