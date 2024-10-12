#include <Engine/System/ResourceManager.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/UI/Text.hpp>
#include <Engine/Window/Windower.hpp>
#include "sstream"
#include <list>


void Text::Awake()
{
	//sfText.setFont(ResourceManager::GetFont(m_font));
	sfText.setFillColor({ 255,255,255 });
	OnEditable(IEventOnEditable::State::Both);
}
void Text::OnDraw() 
{
	OnEditable(IEventOnEditable::Both);
	Windower::Draw(sfText);
}

void Text::OnEditable(IEventOnEditable::State)
{
	modText = rawText;
	switch (horizontalOverflow)
	{
	case Text::HorizontalOverflow::Overflow:
		// без изменений
		break;
	case Text::HorizontalOverflow::Wrapping:
		RestructText_HorWrapping();
		break;
	}

	switch (verticalOverflow)
	{
	case Text::VerticalOverflow::Overflow:
		// без изменений
		break;
	case Text::VerticalOverflow::Ellipses:
		RestructText_VerEllipses();
		break;
	case Text::VerticalOverflow::Cropping:
		RestructText_VerCropping();
		break;
	}

	if (m_alig_H == AlignmentHorizontal::Width) {
		RestructText_WidthNormal();
	}

	sfText.setString(modText);
	aabb = sfText.getLocalBounds();

	Vector2 calc_pos;
	switch (m_alig_H)
	{
	case AlignmentHorizontal::Left:
	case AlignmentHorizontal::Width:
		calc_pos.x = GetGameObject()->transform->GetX(Transform::Type::Global, Transform::Point::LU) + margin.left;
		break;
	case AlignmentHorizontal::Center:
		calc_pos.x = GetGameObject()->transform->GetX(Transform::Type::Global, Transform::Point::CU) - aabb.width / 2 + (margin.left-margin.right)/2;
		break;
	case AlignmentHorizontal::Right:
		calc_pos.x = GetGameObject()->transform->GetX(Transform::Type::Global, Transform::Point::RU) - aabb.width - margin.right;
		break;
	}

	switch (m_alig_V)
	{
	case AlignmentVertical::Top:
		calc_pos.y = GetGameObject()->transform->GetY(Transform::Type::Global, Transform::Point::LU) + margin.top;
		break;
	case AlignmentVertical::Center:
		calc_pos.y = GetGameObject()->transform->GetY(Transform::Type::Global, Transform::Point::LC) - aabb.height / 2 + (margin.top - margin.bottom) / 2;
		break;
	case AlignmentVertical::Bottom:
		calc_pos.y = GetGameObject()->transform->GetY(Transform::Type::Global, Transform::Point::LD) - aabb.height - margin.bottom;
		break;
	}

	sfText.setPosition(calc_pos - Vector2(aabb.left, aabb.top));

}


void Text::SetText(std::wstring txt) {
	rawText = txt;
	OnEditable(IEventOnEditable::State::Both);
}
void Text::SetStyle(uint32_t style)
{
	sfText.setStyle(style);
	OnEditable(IEventOnEditable::State::Both);
}
void Text::SetTextFillColor(RGBA c)
{
	sfText.setFillColor(c);
}
void Text::SetTextOutlineColor(RGBA c) {
	sfText.setOutlineColor(c);
}
void Text::SetOutlineThickness(float thickness) {
	sfText.setOutlineThickness(thickness);
}
void Text::SetFont(std::string font)
{
	if (m_font == font) return;
	m_font = font;
	//sfText.setFont(ResourceManager::GetFont(font));
	OnEditable(IEventOnEditable::State::Both);
}
void Text::SetCharacterSize(uint32_t size)
{
	sfText.setCharacterSize(size);
	OnEditable(IEventOnEditable::State::Both);
}
void Text::SetAlignment(AlignmentHorizontal alig)
{
	m_alig_H = alig;
	OnEditable(IEventOnEditable::State::Both);
}
void Text::SetAlignment(AlignmentVertical alig)
{
	m_alig_V = alig;
	OnEditable(IEventOnEditable::State::Both);
}
void Text::SetHorizontalOverflow(HorizontalOverflow ho)
{
	horizontalOverflow = ho;
	OnEditable(IEventOnEditable::State::Both);
}
void Text::SetVerticalOverflow(VerticalOverflow vo)
{
	verticalOverflow = vo;
	OnEditable(IEventOnEditable::State::Both);
}

void Text::SetMargin(float left, float top, float right, float bottom)
{
	margin = { left, top, right, bottom };
}

void Text::SetMarginLeft(float m)
{
	margin.left = m;
}

void Text::SetMarginTop(float m)
{
	margin.top = m;
}

void Text::SetMarginRight(float m)
{
	margin.right = m;
}

void Text::SetMarginBottom(float m)
{
	margin.bottom = m;
}



std::wstring Text::GetText() {
	return rawText;
}
uint32_t Text::GetStyle() {
	return sfText.getStyle();
}
RGBA Text::GetTextFillColor() {
	return sfText.getFillColor();
}
RGBA Text::GetTextOutlineColor() {
	return sfText.getOutlineColor();
}
float Text::GetOutlineThickness() {
	return sfText.getOutlineThickness();
}
std::string Text::GetFont()
{
	return m_font;
}
uint32_t Text::GetCharacterSize()
{
	return sfText.getCharacterSize();
}
Text::AlignmentHorizontal Text::getAlignmentH()
{
	return m_alig_H;
}
Text::AlignmentVertical Text::getAlignmentV()
{
	return m_alig_V;
}
Text::HorizontalOverflow Text::GetHorizontalOverflow()
{
	return horizontalOverflow;
}
Text::VerticalOverflow Text::GetVerticalOverflow()
{
	return verticalOverflow;
}

Text::Margin Text::GetMargin()
{
	return margin;
}

float Text::GetMarginLeft()
{
	return margin.left;
}

float Text::GetMarginTop()
{
	return margin.top;
}

float Text::GetMarginRight()
{
	return margin.right;
}

float Text::GetMarginBottom()
{
	return margin.bottom;
}

struct TextWord {
	std::wstring word;
	float size{ 0 };
};
struct TextLine {
	std::list<TextWord> words;
	float size{ 0 };
};
struct TextLine2 {
	std::wstring line;
	float size{ 0 };
	float width{ 0 };
};
std::pair<std::wstring, std::wstring> Text::Split(std::wstring text, float width) {
	float line_size{ 0 }, cnt{ 0 };
	for (auto u : text) {
		sfText.setString(u);
		sf::FloatRect fr = sfText.getLocalBounds();
		line_size += fr.width + fr.left;
		if (line_size > width) {
			return {text.substr(0, cnt), text.substr(cnt)};
		}
		cnt++;
	}
	return { text, L""};
}
void Text::RestructText_HorWrapping()
{
	wchar_t symbol; 
	std::list<TextLine> lines(1);
	std::wstring newText, line, word;
	std::wstringstream stream(modText);
	float line_size{ 0 }, word_size{ 0 }, symbol_size{ 0 };


	while (stream >> std::noskipws >> symbol)
	{
		if (symbol == '\n') {
			lines.back().size = line_size;
			lines.emplace_back();
			line_size = 0;
			continue;
		}

		sfText.setString(symbol);
		sf::FloatRect fr = sfText.getLocalBounds();
		symbol_size = fr.width + fr.left;

		if (symbol == ' ' || symbol == '\t') {
			if (!word.empty()) {
				lines.back().words.emplace_back(word, word_size);
			}
			word = L""; word += symbol;
			lines.back().words.emplace_back(word, symbol_size);
			line_size += word_size + symbol_size;
			word = L"";
			word_size = 0;
			continue;
		}
		word += symbol;
		word_size += symbol_size;
	}
	if (!word.empty()) {
		lines.back().words.emplace_back(word, word_size);
	}
	line_size += word_size;
	lines.back().size = line_size;
	size_t cnt{ 0 }; bool new_line{ true }, empty_line{ true };

	for (auto line : lines) {
		line_size = 0;
		new_line = true;
		empty_line = true;
		for (auto word : line.words) {
			line_size += word.size;
			if (line_size > GetGameObject()->transform->GetWidth() - margin.left - margin.right) {
				if (!newText.empty() && newText.back() != '\n') {
					while (newText.back() == ' ') {
						newText.pop_back();
					}
					newText += '\n';
					new_line = true;
					empty_line = true;
				}
				line_size = word.size;
			}
			if (new_line && word.word != L" " || !new_line) {
				newText += word.word;
				empty_line = false;
			}
			new_line = false;
		}
		cnt++;
		if (cnt != lines.size() && !empty_line) {
			newText += '\n';
		}
	}

	modText = newText;
}

void Text::RestructText_VerEllipses()
{
	wchar_t symbol;
	std::list<TextLine2> lines(1);
	std::wstring newText, line;
	std::wstringstream stream(modText);
	float line_size{ 0 }, line_width{ 0 };


	while (stream >> std::noskipws >> symbol)
	{
		if (symbol == '\n') {
			lines.back().size = line_size;
			lines.back().width = line_width;
			lines.emplace_back();
			line_size = 0;
			line_width = 0;
			continue;
		}

		sfText.setString(symbol);
		sf::FloatRect fr = sfText.getLocalBounds();
		if (symbol == ' ' || symbol == '\t') {
			line_size = std::max(line_size, (float)sfText.getCharacterSize());
		}
		else {
			line_size = std::max(line_size, fr.height + fr.top);
		}
		line_width += fr.width + fr.left;

		lines.back().line += symbol;
	}
	lines.back().size = line_size;
	lines.back().width = line_width;

	size_t cnt{ 0 };
	float size{ 0 };
	TextLine2* last_line{nullptr};

	for (auto& line : lines) {
		size += line.size;
		if (size > GetGameObject()->transform->GetHeight() - margin.top - margin.bottom) {
			goto RestructText_VerCropping_point;
		}

		last_line = &line;
		newText += line.line;
		newText += '\n';
		cnt++;
	}

RestructText_VerCropping_point:
	if (!newText.empty())
		newText.pop_back();

	modText = newText;

	sfText.setString(L"...");
	sf::FloatRect fr = sfText.getLocalBounds();
	float ellipses_size = fr.width + fr.left;

	if (last_line) {
		size = last_line->width;
		if ((last_line == &lines.back()) && (size > GetGameObject()->transform->GetWidth() - margin.left - margin.right) || (last_line != &lines.back())) {

			while (size > 0 && (size + ellipses_size > GetGameObject()->transform->GetWidth() - margin.left - margin.right)) {
				sfText.setString(modText.back());
				sf::FloatRect fr = sfText.getLocalBounds();
				size -= fr.width + fr.left;
				modText.pop_back();
			}
			while (!modText.empty() && modText.back() == ' ') {
				modText.pop_back();
			}
			if (size > 0)
				modText += L"...";
		}
	}
}

void Text::RestructText_VerCropping()
{
	wchar_t symbol;
	std::list<TextLine2> lines(1);
	std::wstring newText, line;
	std::wstringstream stream(modText);
	float line_size{ 0 };


	while (stream >> std::noskipws >> symbol)
	{
		if (symbol == '\n') {
			lines.back().size = line_size;
			lines.emplace_back();
			line_size = 0;
			continue;
		}

		if (symbol == ' ' || symbol == '\t') {
			line_size = std::max(line_size, (float)sfText.getCharacterSize());
		}
		else {
			sfText.setString(symbol);
			sf::FloatRect fr = sfText.getLocalBounds();
			line_size = std::max(line_size, fr.height + fr.top);
		}

		lines.back().line += symbol;
	}
	lines.back().size = line_size;

	size_t cnt{ 0 };
	float size{ 0 };

	for (auto line : lines) {
		size += line.size;
		if (size > GetGameObject()->transform->GetHeight() - margin.top - margin.bottom) {
			goto RestructText_VerCropping_point;
		}

		newText += line.line;
		newText += '\n';
	}

RestructText_VerCropping_point:
	if (!newText.empty())
		newText.pop_back();
	modText = newText;

}

void Text::RestructText_WidthNormal()
{
}

//
//std::wstring Text::RestructText_InOneLine() {
//	std::wstring modText = rawText;
//	if (rawText.empty()) {
//		sfText.setString("X");
//		aabb = sfText.getLocalBounds();
//		sfText.setString("");
//	}
//	else {
//		sfText.setString(modText);
//		aabb = sfText.getLocalBounds();
//	}
//	float w = aabb.width;
//	if (w >= m_normalWidth) {
//		switch (m_alig_H)
//		{
//		case AlignmentHorizontal::Center:
//			GetGameObject()->transform->SetWidth(w + sfText.getCharacterSize() / 3.f);
//			break;
//		case AlignmentHorizontal::Left:
//		case AlignmentHorizontal::Right:
//			GetGameObject()->transform->SetWidth(w + sfText.getCharacterSize() / 6.f);
//			break;
//		case AlignmentHorizontal::Width:
//			GetGameObject()->transform->SetWidth(w);
//			break;
//		}
//		return modText;
//	}
//	GetGameObject()->transform->SetWidth(m_normalWidth);
//	return modText;
//}
//std::wstring Text::RestructText_InfiniteWrap() {
//	std::wstring modText;
//	sf::Text T_text;
//	T_text.setCharacterSize(sfText.getCharacterSize());
//	T_text.setStyle(GetStyle());
//	T_text.setFont(*sfText.getFont());
//	sf::FloatRect _aabb;
//
//	std::vector<std::wstring> split_text(1); std::vector<Vector2> sizes;
//	for (auto const& u : rawText) {
//		if (u == ' ' || u == '\n' || u == '\t') {
//			if (!split_text.back().empty()) {
//				split_text.emplace_back();
//				split_text.back() += u;
//				split_text.emplace_back();
//				continue;
//			}
//		}
//		split_text.back() += u;
//	}
//
//	if (!split_text.empty()) {
//
//		for (auto u : split_text) { // вычисление всех размеров
//			T_text.setString(u);
//			_aabb = T_text.getLocalBounds();
//			sizes.emplace_back(_aabb.width, _aabb.height);
//		}
//
//		bool* wraps = new bool[split_text.size()]; // какое слово переносим
//		float counter = 0;
//		float total_height = 0, now_height = 0;
//
//		for (size_t i = 0; i < split_text.size(); i++) // вычисление переносов
//		{
//			counter += sizes[i].x;
//			now_height = std::max(now_height, sizes[i].y);
//
//			if (counter > GetGameObject()->transform->GetWidth()) {
//				wraps[i] = true;
//				counter = sizes[i].x;
//				continue;
//			}
//
//			wraps[i] = false;
//		}
//
//		std::vector<std::wstring> lines{ split_text.front() };
//
//		for (size_t i = 1; i < split_text.size(); i++)
//		{
//			if (wraps[i]) {
//				size_t ofs = 0;
//				for (size_t j = 0; j < lines.back().size(); j++)
//				{
//					char c = lines.back()[j];
//					if (c == ' ' || c == '\n' || c == '\t') {
//						lines.back().erase(lines.back().begin() + j - ofs);
//						ofs++;
//						continue;
//					}
//					break;
//				}
//
//				if (!lines.back().empty())
//					for (size_t j = lines.back().size(); j > 0; j--)
//					{
//						char c = lines.back()[j-1];
//						if (c == ' ' || c == '\n' || c == '\t') {
//							lines.back().erase(lines.back().begin() + j - 1);
//							continue;
//						}
//						break;
//					}
//				auto s = lines.back();
//				if (!s.empty())
//					lines.emplace_back();
//			}
//
//			lines.back() += split_text[i];
//		}
//
//		delete[] wraps;
//
//		std::wstring final_string{ lines.front() };
//
//		for (size_t i = 1; i < lines.size(); i++)
//		{
//			final_string += L'\n' + lines[i];
//		}
//
//		modText = final_string;
//		if (modText.empty()) {
//			sfText.setString("|");
//			aabb = sfText.getLocalBounds();
//			aabb.width = 0.f;
//			sfText.setString("");
//		}
//		else {
//			sfText.setString(final_string);
//			aabb = sfText.getLocalBounds();
//		}
//
//		switch (m_alig_V)
//		{
//		case AlignmentVertical::Center:
//			GetGameObject()->transform->SetHeight(aabb.height + sfText.getCharacterSize() / 3.f);
//			break;
//		case AlignmentVertical::Top:
//		case AlignmentVertical::Bottom:
//			GetGameObject()->transform->SetHeight(aabb.height + sfText.getCharacterSize() / 6.f);
//			break;
//		}
//		return modText;
//	}
//}
//std::wstring Text::RestructText_Bounded() {
//	std::wstring modText;
//	sf::Text T_text;
//	T_text.setCharacterSize(sfText.getCharacterSize());
//	T_text.setStyle(GetStyle());
//	T_text.setFont(*sfText.getFont());
//	sf::FloatRect _aabb;
//
//	std::vector<std::wstring> split_text(1); std::vector<Vector2> sizes;
//	for (auto const& u : rawText) {
//		if (u == ' ' || u == '\n' || u == '\t') {
//			if (!split_text.back().empty()) {
//				split_text.emplace_back();
//				split_text.back() += u;
//				split_text.emplace_back();
//				continue;
//			}
//		}
//		split_text.back() += u;
//	}
//
//	if (!split_text.empty()) {
//
//		for (auto u : split_text) { // вычисление всех размеров
//			T_text.setString(u);
//			_aabb = T_text.getLocalBounds();
//			sizes.emplace_back(_aabb.width, _aabb.height);
//		}
//
//		bool* wraps = new bool[split_text.size()]; // какое слово переносим
//		// определять не только какое слово переносить, но и сколько строк влезет в rect
//		// центровка по верх/середина/низ только для первой строки
//		// первая строка точно есть
//		// если слова не влязиют по строкам, то в конце строки троеточие
//		// выравнивать по центру строки которые влазиют в rect!
//		float counter = 0;
//		float total_height = 0, now_height = 0;
//
//		for (size_t i = 0; i < split_text.size(); i++) // вычисление переносов
//		{
//			counter += sizes[i].x;
//			now_height = std::max(now_height, sizes[i].y);
//
//			if (counter > GetGameObject()->transform->GetWidth()) {
//				wraps[i] = true;
//				counter = sizes[i].x;
//				continue;
//			}
//
//			wraps[i] = false;
//		}
//
//		std::vector<std::wstring> lines{ split_text.front() };
//
//		for (size_t i = 1; i < split_text.size(); i++)
//		{
//			if (wraps[i]) {
//				size_t ofs = 0;
//				for (size_t j = 0; j < lines.back().size(); j++)
//				{
//					char c = lines.back()[j];
//					if (c == ' ' || c == '\n' || c == '\t') {
//						lines.back().erase(lines.back().begin() + j - ofs);
//						ofs++;
//						continue;
//					}
//					break;
//				}
//				if (lines.back() != L"")
//					for (size_t j = lines.back().size(); j > 0; j--)
//					{
//						char c = lines.back()[j-1];
//						if (c == ' ' || c == '\n' || c == '\t') {
//							lines.back().erase(lines.back().begin() + j - 1);
//							continue;
//						}
//						break;
//					}
//				auto s = lines.back();
//				if (!s.empty())
//					lines.emplace_back();
//			}
//
//			lines.back() += split_text[i];
//		}
//
//		delete[] wraps;
//
//		std::wstring final_string{ lines.front() };
//
//		for (size_t i = 1; i < lines.size(); i++)
//		{
//			T_text.setString(final_string + L'\n' + lines[i]);
//			_aabb = T_text.getLocalBounds();
//			if (_aabb.height > GetGameObject()->transform->GetHeight()) {
//				break;
//			}
//			final_string += L'\n' + lines[i];
//		}
//
//		modText = final_string;
//		if (modText.empty()) {
//			sfText.setString("|");
//			aabb = sfText.getLocalBounds();
//			sfText.setString("");
//		}
//		else {
//			sfText.setString(final_string);
//			aabb = sfText.getLocalBounds();
//		}
//	}
//	return modText;
//}

BasicClass* Text::New() { return new Text(); }      
BasicClass* Text::Copy() { return new Text(*this); }

std::string Text::GetName() { return "Text"; }
size_t Text::GetHash() { return typeid(Text).hash_code(); }

void Text::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		
		
		sfText = sf::Text();
		rawText = std::wstring();
		modText = std::wstring();
		m_font = std::string("Fonts/times.ttf");
		m_alig_H = AlignmentHorizontal(AlignmentHorizontal::Center);
		m_alig_V = AlignmentVertical(AlignmentVertical::Center);
		horizontalOverflow = HorizontalOverflow(HorizontalOverflow::Overflow);
		verticalOverflow = VerticalOverflow(VerticalOverflow::Overflow);
		margin = Margin();
		aabb = sf::FloatRect();
		m_normalWidth = float(100.F);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "IsActive", [&]() {  }},
		{ "gameObject", [&]() {  }},
		{ "sfText", [&]() { sfText = sf::Text(); }},
		{ "rawText", [&]() { rawText = std::wstring(); }},
		{ "modText", [&]() { modText = std::wstring(); }},
		{ "m_font", [&]() { m_font = std::string("Fonts/times.ttf"); }},
		{ "m_alig_H", [&]() { m_alig_H = AlignmentHorizontal(AlignmentHorizontal::Center); }},
		{ "m_alig_V", [&]() { m_alig_V = AlignmentVertical(AlignmentVertical::Center); }},
		{ "horizontalOverflow", [&]() { horizontalOverflow = HorizontalOverflow(HorizontalOverflow::Overflow); }},
		{ "verticalOverflow", [&]() { verticalOverflow = VerticalOverflow(VerticalOverflow::Overflow); }},
		{ "margin", [&]() { margin = Margin(); }},
		{ "aabb", [&]() { aabb = sf::FloatRect(); }},
		{ "m_normalWidth", [&]() { m_normalWidth = float(100.F); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Text::GetFields()
{
    return 
	{
		{ "IsActive", SVariable(IsActive)},
		{ "gameObject", SVariable(gameObject)},
		{ "sfText", SVariable(sfText)},
		{ "rawText", SVariable(rawText)},
		{ "modText", SVariable(modText)},
		{ "m_font", SVariable(m_font)},
		{ "m_alig_H", SVariable(m_alig_H)},
		{ "m_alig_V", SVariable(m_alig_V)},
		{ "horizontalOverflow", SVariable(horizontalOverflow)},
		{ "verticalOverflow", SVariable(verticalOverflow)},
		{ "margin", SVariable(margin)},
		{ "aabb", SVariable(aabb)},
		{ "m_normalWidth", SVariable(m_normalWidth)},

    };
}
SVariable Text::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "IsActive", [&]() { return SVariable(IsActive); }},
		{ "gameObject", [&]() { return SVariable(gameObject); }},
		{ "sfText", [&]() { return SVariable(sfText); }},
		{ "rawText", [&]() { return SVariable(rawText); }},
		{ "modText", [&]() { return SVariable(modText); }},
		{ "m_font", [&]() { return SVariable(m_font); }},
		{ "m_alig_H", [&]() { return SVariable(m_alig_H); }},
		{ "m_alig_V", [&]() { return SVariable(m_alig_V); }},
		{ "horizontalOverflow", [&]() { return SVariable(horizontalOverflow); }},
		{ "verticalOverflow", [&]() { return SVariable(verticalOverflow); }},
		{ "margin", [&]() { return SVariable(margin); }},
		{ "aabb", [&]() { return SVariable(aabb); }},
		{ "m_normalWidth", [&]() { return SVariable(m_normalWidth); }},

    } [name] ();
}

std::vector<std::string> const& Text::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"IsActive",
		"gameObject",
		"sfText",
		"rawText",
		"modText",
		"m_font",
		"m_alig_H",
		"m_alig_V",
		"horizontalOverflow",
		"verticalOverflow",
		"margin",
		"aabb",
		"m_normalWidth",

    };
    return v;
}

bool Text::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "IsActive", 
		 "gameObject", 
		 "sfText", 
		 "rawText", 
		 "modText", 
		 "m_font", 
		 "m_alig_H", 
		 "m_alig_V", 
		 "horizontalOverflow", 
		 "verticalOverflow", 
		 "margin", 
		 "aabb", 
		 "m_normalWidth", 
  
    };
    return v.contains(name);
}



Json Text::Serialize()
{
    return "";
}

void Text::Deserialize(Json const& json)
{
}

Text::_::_() {
    Bridge::componentTable[typeid(Text).hash_code()].name = "Text";
    Bridge::componentTable[typeid(Text).hash_code()].variables = 
    {
		 "IsActive", 
		 "gameObject", 
		 "sfText", 
		 "rawText", 
		 "modText", 
		 "m_font", 
		 "m_alig_H", 
		 "m_alig_V", 
		 "horizontalOverflow", 
		 "verticalOverflow", 
		 "margin", 
		 "aabb", 
		 "m_normalWidth", 
  
    };
    Bridge::componentTable[typeid(Text).hash_code()].get = []() { return std::make_shared<Text>(); };
}
Text::_::~_() {
    Bridge::componentTable.erase(typeid(Text).hash_code());
}


BasicClass* Text::Margin::New() { return new Text::Margin(); }      
BasicClass* Text::Margin::Copy() { return new Text::Margin(*this); }

std::string Text::Margin::GetName() { return "Text::Margin"; }
size_t Text::Margin::GetHash() { return typeid(Text::Margin).hash_code(); }

void Text::Margin::Reset(std::string_view const& name)
{
    if (name.empty()) 
	{
		left = float(0);
		top = float(0);
		right = float(0);
		bottom = float(0);

        return;
    }

    std::unordered_map<std::string_view, std::function<void()>>
    {
		{ "left", [&]() { left = float(0); }},
		{ "top", [&]() { top = float(0); }},
		{ "right", [&]() { right = float(0); }},
		{ "bottom", [&]() { bottom = float(0); }},

    } [name] ();
}

std::vector<std::pair<const std::string, SVariable>> Text::Margin::GetFields()
{
    return 
	{
		{ "left", SVariable(left)},
		{ "top", SVariable(top)},
		{ "right", SVariable(right)},
		{ "bottom", SVariable(bottom)},

    };
}
SVariable Text::Margin::GetField(std::string_view const& name)
{
    return std::unordered_map<std::string_view, std::function<SVariable()>>
	{
		{ "left", [&]() { return SVariable(left); }},
		{ "top", [&]() { return SVariable(top); }},
		{ "right", [&]() { return SVariable(right); }},
		{ "bottom", [&]() { return SVariable(bottom); }},

    } [name] ();
}

std::vector<std::string> const& Text::Margin::GetFieldNames()
{ 
    static std::vector<std::string> v{ 
		"left",
		"top",
		"right",
		"bottom",

    };
    return v;
}

bool Text::Margin::HasFieldName(std::string_view const& name) {
    static std::unordered_set<std::string_view> v
    {
		 "left", 
		 "top", 
		 "right", 
		 "bottom", 
  
    };
    return v.contains(name);
}



Json Text::Margin::Serialize()
{
    return "";
}

void Text::Margin::Deserialize(Json const& json)
{
}

Text::Margin::_::_() {
    Bridge::componentTable[typeid(Text::Margin).hash_code()].name = "Text::Margin";
    Bridge::componentTable[typeid(Text::Margin).hash_code()].variables = 
    {
		 "left", 
		 "top", 
		 "right", 
		 "bottom", 
  
    };
    Bridge::componentTable[typeid(Text::Margin).hash_code()].get = []() { return std::make_shared<Text::Margin>(); };
}
Text::Margin::_::~_() {
    Bridge::componentTable.erase(typeid(Text::Margin).hash_code());
}

static inline struct __EnumInfoBase_Text__AlignmentHorizontal
{
	__EnumInfoBase_Text__AlignmentHorizontal()
	{
		Bridge::enumTable[typeid(Text::AlignmentHorizontal).hash_code()].name = "Text__AlignmentHorizontal";
		Bridge::enumTable[typeid(Text::AlignmentHorizontal).hash_code()].GetKeyValueMap =
		{
			{(size_t)Text::AlignmentHorizontal::Left, "Left"},
			{(size_t)Text::AlignmentHorizontal::Center, "Center"},
			{(size_t)Text::AlignmentHorizontal::Right, "Right"},
			{(size_t)Text::AlignmentHorizontal::Width, "Width"},
		};
		Bridge::enumTable[typeid(Text::AlignmentHorizontal).hash_code()].GetValueKeyMap =
		{
			{"Left", (size_t)Text::AlignmentHorizontal::Left}, 
			{"Center", (size_t)Text::AlignmentHorizontal::Center}, 
			{"Right", (size_t)Text::AlignmentHorizontal::Right}, 
			{"Width", (size_t)Text::AlignmentHorizontal::Width}, 
       };
	}
	~__EnumInfoBase_Text__AlignmentHorizontal()
	{
		Bridge::enumTable.erase(typeid(Text::AlignmentHorizontal).hash_code());
	}
} __enumInfoBase_Text__AlignmentHorizontal;

static inline struct __EnumInfoBase_Text__AlignmentVertical
{
	__EnumInfoBase_Text__AlignmentVertical()
	{
		Bridge::enumTable[typeid(Text::AlignmentVertical).hash_code()].name = "Text__AlignmentVertical";
		Bridge::enumTable[typeid(Text::AlignmentVertical).hash_code()].GetKeyValueMap =
		{
			{(size_t)Text::AlignmentVertical::Top, "Top"},
			{(size_t)Text::AlignmentVertical::Center, "Center"},
			{(size_t)Text::AlignmentVertical::Bottom, "Bottom"},
		};
		Bridge::enumTable[typeid(Text::AlignmentVertical).hash_code()].GetValueKeyMap =
		{
			{"Top", (size_t)Text::AlignmentVertical::Top}, 
			{"Center", (size_t)Text::AlignmentVertical::Center}, 
			{"Bottom", (size_t)Text::AlignmentVertical::Bottom}, 
       };
	}
	~__EnumInfoBase_Text__AlignmentVertical()
	{
		Bridge::enumTable.erase(typeid(Text::AlignmentVertical).hash_code());
	}
} __enumInfoBase_Text__AlignmentVertical;

static inline struct __EnumInfoBase_Text__HorizontalOverflow
{
	__EnumInfoBase_Text__HorizontalOverflow()
	{
		Bridge::enumTable[typeid(Text::HorizontalOverflow).hash_code()].name = "Text__HorizontalOverflow";
		Bridge::enumTable[typeid(Text::HorizontalOverflow).hash_code()].GetKeyValueMap =
		{
			{(size_t)Text::HorizontalOverflow::Overflow, "Overflow"},
			{(size_t)Text::HorizontalOverflow::Wrapping, "Wrapping"},
		};
		Bridge::enumTable[typeid(Text::HorizontalOverflow).hash_code()].GetValueKeyMap =
		{
			{"Overflow", (size_t)Text::HorizontalOverflow::Overflow}, 
			{"Wrapping", (size_t)Text::HorizontalOverflow::Wrapping}, 
       };
	}
	~__EnumInfoBase_Text__HorizontalOverflow()
	{
		Bridge::enumTable.erase(typeid(Text::HorizontalOverflow).hash_code());
	}
} __enumInfoBase_Text__HorizontalOverflow;

static inline struct __EnumInfoBase_Text__VerticalOverflow
{
	__EnumInfoBase_Text__VerticalOverflow()
	{
		Bridge::enumTable[typeid(Text::VerticalOverflow).hash_code()].name = "Text__VerticalOverflow";
		Bridge::enumTable[typeid(Text::VerticalOverflow).hash_code()].GetKeyValueMap =
		{
			{(size_t)Text::VerticalOverflow::Overflow, "Overflow"},
			{(size_t)Text::VerticalOverflow::Ellipses, "Ellipses"},
			{(size_t)Text::VerticalOverflow::Cropping, "Cropping"},
		};
		Bridge::enumTable[typeid(Text::VerticalOverflow).hash_code()].GetValueKeyMap =
		{
			{"Overflow", (size_t)Text::VerticalOverflow::Overflow}, 
			{"Ellipses", (size_t)Text::VerticalOverflow::Ellipses}, 
			{"Cropping", (size_t)Text::VerticalOverflow::Cropping}, 
       };
	}
	~__EnumInfoBase_Text__VerticalOverflow()
	{
		Bridge::enumTable.erase(typeid(Text::VerticalOverflow).hash_code());
	}
} __enumInfoBase_Text__VerticalOverflow;
