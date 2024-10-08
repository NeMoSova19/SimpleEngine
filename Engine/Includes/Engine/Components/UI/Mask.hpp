#pragma once
#include <Engine/System/Component.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <Engine/Settings.hpp>

class VISUALIZER_DLL Mask :  public virtual BasicClass, public Component
{
public:
	void SetPadding(float left, float top, float right, float bottom);
	//void Update() override;
	//void RUpdate() override;
	sf::FloatRect GetRect() const;
	static sf::FloatRect Combine(sf::FloatRect fr1, sf::FloatRect fr2);
private:
	float left_p{ 0 }, top_p{ 0 }, right_p{ 0 }, bottom_p{ 0 };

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

