#pragma once
#include <string>
#include <ImGUI/ImGUI.hpp>
#include <SFML/Graphics/Color.hpp>
#include <Engine/Serialization/Serialization.hpp>

#pragma warning (disable: 4244) // преобразование : возможна потеря данных

struct RGBA;
struct HSVA;

//struct RenderStates {
//	sf::Shader* shader{nullptr};
//	sf::Texture* texture{nullptr};
//};

struct HSVA : Object
{
	uint16_t h{ 0 }; // 0..360
	uint8_t s{ 255 }, v{ 255 }, a{ 255 }; // 0..255

	HSVA() = default;
	HSVA(uint16_t h, uint8_t s, uint8_t v, uint8_t a = 255);
	~HSVA() = default;

	RGBA Convert2RGBA() const;
	std::string ToString() const;

	operator RGBA() const;
	operator sf::Color() const;

	CLASSREGISTER1(HSVA)
	DEFINEVAR(HSVA, h)
	DEFINEVAR(HSVA, s)
	DEFINEVAR(HSVA, v)
	DEFINEVAR(HSVA, a)
		type->inspectorView = [](Object* obj, std::string name, size_t id) {
		auto ptr = dynamic_cast<HSVA*>(obj);
		if (!ptr) return; // Если объект не является RGBA, выходим

		ImVec4 color((float)ptr->h / 360.0f, (float)ptr->s / 255.0f, (float)ptr->v / 255.0f, (float)ptr->a / 255.0f);

		if (ImGui::ColorEdit4(std::format("##HSVA{}{}", name, id).c_str(), (float*)&color, ImGuiColorEditFlags_DisplayHSV | ImGuiColorEditFlags_AlphaBar)) {
			ptr->h = static_cast<uint8_t>(color.x * 360);
			ptr->s = static_cast<uint8_t>(color.y * 255);
			ptr->v = static_cast<uint8_t>(color.z * 255);
			ptr->a = static_cast<uint8_t>(color.w * 255);
		}
		ImGui::NextColumn();
		};
	CLASSREGISTER2()
};

struct RGBA : Object
{
	uint8_t r{ 255 }, g{ 255 }, b{ 255 }, a{ 255 }; // 0..255

	RGBA() = default;
	RGBA(sf::Color sf_col);
	RGBA(uint8_t red, uint8_t green, uint8_t blue, uint8_t alpha = 255);
	~RGBA() = default;

	void Shift();
	HSVA Convert2HSVA() const;
	std::string ToString() const;

	operator HSVA() const;
	operator sf::Color() const;
	RGBA operator* (RGBA const& col) const;
	RGBA& operator*= (RGBA const& col);
	RGBA operator >>(size_t n) const;
	RGBA operator <<(size_t n) const;
	bool operator == (RGBA const& other) const;

	static RGBA Lerp(RGBA const& a, RGBA const& b, float t);

	static RGBA Random();
	static bool RGB_equals(RGBA const& col1, RGBA const& col2);
	static bool RGBA_equals(RGBA const& col1, RGBA const& col2);

	static RGBA Black;
	static RGBA Red;
	static RGBA Green;
	static RGBA Blue;
	static RGBA Yellow;
	static RGBA Cyan;
	static RGBA Magenta;
	static RGBA White;

	static RGBA Amber;
	static RGBA Pink;
	static RGBA PoisonGreen;
	static RGBA SpringGreen;
	static RGBA Azure;
	static RGBA Violet;

	static RGBA Transparent;

	CLASSREGISTER1(RGBA)
	DEFINEVAR(RGBA, r)
	DEFINEVAR(RGBA, g)
	DEFINEVAR(RGBA, b)
	DEFINEVAR(RGBA, a)
	type->inspectorView = [](Object* obj, std::string name, size_t id) {
		auto ptr = dynamic_cast<RGBA*>(obj);
		if (!ptr) return; // Если объект не является RGBA, выходим

		ImVec4 color((float)ptr->r / 255.0f, (float)ptr->g / 255.0f, (float)ptr->b / 255.0f, (float)ptr->a / 255.0f);

		if (ImGui::ColorEdit4(std::format("##RGBA{}{}", name, id).c_str(), (float*)&color, ImGuiColorEditFlags_DisplayRGB | ImGuiColorEditFlags_AlphaBar)) {
			ptr->r = static_cast<uint8_t>(color.x * 255);
			ptr->g = static_cast<uint8_t>(color.y * 255);
			ptr->b = static_cast<uint8_t>(color.z * 255);
			ptr->a = static_cast<uint8_t>(color.w * 255);
		}
		ImGui::NextColumn();
	};
	CLASSREGISTER2()
};