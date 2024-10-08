#pragma	once
#include <Engine/System/Component.hpp>
#include <Engine/Window/Windower.hpp>
//#include <Engine/Components/Test.hpp>

struct Main :    public virtual BasicClass, public Component{
	Main() {
		//Windower::AddEventCallback(sf::Event::EventType::Closed, [&](sf::Event) {CloseWindow(); });
		//Windower::AddEventCallback(sf::Event::EventType::KeyPressed, [](sf::Event e) 
		//	{
		//		if (!e.key.control) 
		//			return; 
		//		if (e.key.code == sf::Keyboard::Key::S) 
		//		{ 
		//			//Saver::Save(); 
		//			std::cout << "Saved\n"; 
		//		}
		//	}
		//);
	}
	void CloseWindow() {
		Windower::Close();
		//Saver::Save();
	}

public:
    BasicClass* New() override; 
    BasicClass* Copy() override;

    std::string GetName() override;
    size_t GetHash() override;
    void Reset(std::string_view const& name = "") override;

    std::vector<std::pair<const std::string, SVariable>> GetFields() override;
    SVariable GetField(std::string_view const& name) override;
    std::vector<std::string> const& GetFieldNames() override;
    bool HasFieldName(std::string_view const& name) override;

    Json Serialize() override;
    void Deserialize(Json const& json) override;

private:
	static inline
	struct _{
		_();
		~_();
	} __init_class__;
};