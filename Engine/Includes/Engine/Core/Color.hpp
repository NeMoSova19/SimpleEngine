#pragma once
#include <string>
#include <ImGUI/ImGUI.hpp>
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
	float h{ 0.f }, s{ 1.f }, v{ 1.f }, a{ 1.f }; // 0..1

	HSVA() = default;

	HSVA(float h, float s, float v, float a = 1.f);
	~HSVA() = default;

	RGBA Convert2RGBA() const;
	std::string ToString() const;

	operator RGBA() const;

	CLASSREGISTER1(HSVA)
	DEFINEVAR(HSVA, h)
	DEFINEVAR(HSVA, s)
	DEFINEVAR(HSVA, v)
	DEFINEVAR(HSVA, a)
		type->inspectorView = [](Type& val, std::string name, size_t id) {
		HSVA value;
		if (val._getter) {
			value = val._getter->Apply().Get<HSVA>();
		}
		else {
			value = val.Get<HSVA>();
		}

		bool edited{ false };

		ImVec4 color(value.h, value.s, value.v, value.a);

		if (ImGui::ColorEdit4(std::format("##HSVA{}{}", name, id).c_str(), (float*)&color, ImGuiColorEditFlags_DisplayHSV | ImGuiColorEditFlags_AlphaBar)) {
			value.h = color.x;
			value.s = color.y;
			value.v = color.z;
			value.a = color.w;
			edited = true;
		}
		ImGui::NextColumn();
		
		if (edited) {
			if (val._setter) {
				val._setter->Apply({ Type::GetType(value) });
			}
			else {
				val.Get<HSVA>() = value;
			}
		}

		};
	CLASSREGISTER2()
};

struct RGBA_ {
	RGBA_() = default;
	RGBA_(float red, float green, float blue, float alpha = 1.f);
	float r{ 1.f }, g{ 1.f }, b{ 1.f }, a{ 1.f }; // 0..1
};

struct RGBA : RGBA_, Object
{
	RGBA() = default;
	RGBA(float red, float green, float blue, float alpha = 1.f);
	~RGBA() = default;

	void Shift();
	HSVA Convert2HSVA() const;
	std::string ToString() const;

	operator HSVA() const;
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
	type->inspectorView = [](Type& val, std::string name, size_t id) {
		RGBA value;
		if (val._getter) {
			value = val._getter->Apply().Get<RGBA>();
		}
		else {
			value = val.Get<RGBA>();
		}

		bool edited{ false };

		ImVec4 color(value.r, value.g, value.b, value.a);

		if (ImGui::ColorEdit4(std::format("##RGBA{}{}", name, id).c_str(), (float*)&color, ImGuiColorEditFlags_DisplayRGB | ImGuiColorEditFlags_AlphaBar)) {
			value.r = color.x;
			value.g = color.y;
			value.b = color.z;
			value.a = color.w;
			edited = true;
		}
		ImGui::NextColumn();

		if (edited) {
			if (val._setter) {
				val._setter->Apply({ Type::GetType(value) });
			}
			else {
				val.Get<RGBA>() = value;
			}
		}

	};
	CLASSREGISTER2()
};