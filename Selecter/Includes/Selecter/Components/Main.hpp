#pragma	once
#include <Engine/System/Component.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Components/Test.hpp>

struct Main : public Component {
	Main() {
		Windower::AddEventCallback(sf::Event::EventType::Closed, [&](sf::Event) {CloseWindow(); });
	}
	void CloseWindow() {
		Windower::Close();
	}

public:
	virtual size_t GetHash() { return typeid(Main).hash_code(); }
};