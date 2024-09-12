#pragma	once
#include <Engine/System/Component.hpp>
#include <Engine/Window/Windower.hpp>
//#include <Engine/Components/Test.hpp>

struct Main : public Component{
	Main() {
		Windower::AddEventCallback(sf::Event::EventType::Closed, [&](sf::Event) {CloseWindow(); });
		Windower::AddEventCallback(sf::Event::EventType::KeyPressed, [](sf::Event e) 
			{
				if (!e.key.control) 
					return; 
				if (e.key.code == sf::Keyboard::Key::S) 
				{ 
					//Saver::Save(); 
					std::cout << "Saved\n"; 
				}
			}
		);
	}
	void CloseWindow() {
		Windower::Close();
		//Saver::Save();
	}

public:
	virtual size_t GetHash() { return typeid(Main).hash_code(); }
};