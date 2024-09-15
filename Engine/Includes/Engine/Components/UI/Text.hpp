#pragma once
#include <Engine/System/StandartTypes.hpp>
#include <Engine/System/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <Engine/Settings.hpp>

struct VISUALIZER_DLL Text :  public virtual BasicClass, public Component, public IEventOnEditable
{
	enum class AlignmentHorizontal
	{
		Left, Center, Right, Width
	};

	enum class AlignmentVertical
	{
		Top, Center, Bottom
	};

	enum class HorizontalOverflow {
		Overflow, Wrapping
	};

	enum class VerticalOverflow {
		Overflow, Ellipses, Cropping
	};

	struct Margin  : public virtual BasicClass {
		Margin() = default;
		Margin(float left, float top, float right, float bottom) : left(left), top(top), right(right), bottom(bottom) {}
		float left{ 0 }, top{ 0 }, right{ 0 }, bottom{ 0 };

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
	
	void OnCreate() override;
	void OnDraw() override;
	void OnEditable(IEventOnEditable::State) override;

	void SetText(std::wstring txt);
	void SetStyle(uint32_t style);
	void SetTextFillColor(RGBA c);
	void SetTextOutlineColor(RGBA c);
	void SetOutlineThickness(float thickness = 0);
	void SetFont(std::string font);
	void SetCharacterSize(uint32_t);
	void SetAlignment(AlignmentHorizontal);
	void SetAlignment(AlignmentVertical);
	void SetHorizontalOverflow(HorizontalOverflow);
	void SetVerticalOverflow(VerticalOverflow);
	void SetMargin(float left = 0, float top = 0, float right = 0, float bottom = 0);
	void SetMarginLeft(float m = 0);
	void SetMarginTop(float m = 0);
	void SetMarginRight(float m = 0);
	void SetMarginBottom(float m = 0);

	std::wstring		GetText();
	uint32_t			GetStyle();
	RGBA				GetTextFillColor();
	RGBA				GetTextOutlineColor();
	float				GetOutlineThickness();
	std::string			GetFont();
	uint32_t		    GetCharacterSize();
	AlignmentHorizontal getAlignmentH();
	AlignmentVertical   getAlignmentV();
	HorizontalOverflow	GetHorizontalOverflow();
	VerticalOverflow	GetVerticalOverflow();
	Margin GetMargin();
	float GetMarginLeft();
	float GetMarginTop();
	float GetMarginRight();
	float GetMarginBottom();

protected:
	//// Текст
	sf::Text sfText; // объект sf::Text
	std::wstring rawText{}; // входная строка
	std::wstring modText{}; // выходная строка

	//// Шрифт
	std::string m_font{ "Fonts/times.ttf" }; // путь до использованного шрифта

	//// Выравнивание
	AlignmentHorizontal m_alig_H{ AlignmentHorizontal::Center }; //
	AlignmentVertical m_alig_V{ AlignmentVertical::Center }; //

	//// Переполнение
	HorizontalOverflow horizontalOverflow{ HorizontalOverflow::Overflow }; //
	VerticalOverflow verticalOverflow{ VerticalOverflow::Overflow }; //

	//// Прочее
	Margin margin; //
	sf::FloatRect aabb; //
	float m_normalWidth{ 100.f }; //

private:
	std::pair<std::wstring, std::wstring> Split(std::wstring text, float width);
	void RestructText_HorWrapping();
	void RestructText_VerEllipses();
	void RestructText_VerCropping();
	void RestructText_WidthNormal();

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