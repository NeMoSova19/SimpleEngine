#include <Engine/System/ResourceManager.hpp>
#include <Engine/Components/UI/LayoutGroup.hpp>
#include <Engine/Components/UI/InputField.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/UI/DropDown.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Toggle.hpp>
#include <Engine/Components/UI/Scroll.hpp>
#include <Engine/Components/UI/Slider.hpp>
#include <Engine/Components/UI/Text.hpp>
#include <Engine/Components/Test.hpp>
#include <Engine/Components/UI/Mask.hpp>
#include <Engine/System/Time.hpp>
#include <format>



void Test::Update() {
	ResourceManager::GetShader("Noise").setUniform("u_size", size);
	ResourceManager::GetShader("Noise").setUniform("u_time", Time::GetTotalTime());
}






void TopBar::OnCreate() {
	auto img = gameObject->AddComponent<Image>();
	img->SetColor(RGBA(100, 100, 100));

	child_toggle = &GameObject::Create();
	child_text = &GameObject::Create();
	del_btn = &GameObject::Create();

	child_toggle->SetParent(gameObject);
	child_text->SetParent(gameObject);
	del_btn->SetParent(gameObject);

	auto* toggle = child_toggle->AddComponent<Toggle>();
	auto* toggle_img = child_toggle->AddComponent<Image>();
	auto* btn_img = del_btn->AddComponent<Image>();
	auto* btn_btn = del_btn->AddComponent<Button>();
	toggle->SetSelect(true);

	auto txt = child_text->AddComponent<Text>();
	txt->SetAlignment(Text::AlignmentHorizontal::Left);
	txt->SetHorizontalOverflow(Text::HorizontalOverflow::Wrapping);
	txt->SetVerticalOverflow(Text::VerticalOverflow::Cropping);
	txt->SetTextFillColor(RGBA::Black);
	txt->SetMarginLeft(10);
}

void TopBar::SetText(std::wstring text) {
	child_text->GetComponent<Text>()->SetText(text);
	OnEditable(IEventOnEditable::State::Both);
}

void TopBar::OnEditable(IEventOnEditable::State) {
	child_toggle->transform->SetSize({ gameObject->transform->GetHeight(), gameObject->transform->GetHeight() });
	child_toggle->transform->SetLocalPosition({ 0,0 }, Transform::Point::LU, Transform::Point::LU);

	del_btn->transform->SetSize({ gameObject->transform->GetHeight(), gameObject->transform->GetHeight() });
	del_btn->transform->SetLocalPosition(child_toggle->transform->GetLocalPosition(Transform::Point::RU, Transform::Point::LU), Transform::Point::LU, Transform::Point::LU);

	child_text->transform->SetSize({ gameObject->transform->GetWidth() - gameObject->transform->GetHeight()*2, gameObject->transform->GetHeight(), });
	child_text->transform->SetLocalPosition({ 0,0 }, Transform::Point::RU, Transform::Point::RU);
	child_text->GetComponent<Text>()->SetCharacterSize(uint32_t(gameObject->transform->GetHeight() * 0.8f));
}







void RightBarConstructor::Clear() {
	update_functions.clear();
	//std::cout << scrollList << '\n';
	scrollList->DeleteChildrens();
}

void RightBarConstructor::Create(GameObject* go) {
	selected = go;
	update_functions.clear();
	scrollList->DeleteChildrens();

	auto& top_bar = GameObject::Create();
	auto* top_bar_comp = top_bar.AddComponent<TopBar>();
	top_bar.transform->SetSize({ gameObject->transform->GetWidth(), 50 });
	top_bar_comp->SetText(std::wstring(go->GetName()));
	top_bar_comp->child_toggle->GetComponent<Toggle>()->SetSelect(go->GetActive());
	top_bar_comp->child_toggle->GetComponent<Toggle>()->SetCallbackOnValueChanged(
		[go](Toggle* t)
		{
			go->SetActive(t->GetSelect());
		}
	);
	update_functions[0].push_back([go, top_bar_comp]()
		{
			top_bar_comp->child_toggle->GetComponent<Toggle>()->SetSelect(go->GetActive());
		}
	);
	top_bar.SetParent(scrollList);

	for (auto u : go->GetComponents()) {
		CreateComponentPage(u)->SetParent(scrollList);
	}

	auto& add_comp = GameObject::Create();
	add_comp.SetParent(scrollList);
	add_comp.AddComponent<Image>();
	auto dd = add_comp.AddComponent<DropDown>();
	std::map<size_t, std::string> m;
	for (auto u : GetClassesData()) {
		if (u.second->isVisible) {
			m[u.first] = u.second->name;
		}
	}
	dd->Create(m);
	add_comp.transform->SetSize({ 300,50 });
	dd->SetCallbackOnSelect(
		[go, this](DropDown*, size_t i)
		{
			go->AddComponent(i);
			isUpdated = true;
		}
	);

	scrollList->GetComponent<VerticalLayoutGroup>()->OnEditable(IEventOnEditable::State::Both);
	scrollList->transform->SetLocalY(0, Transform::Point::CU, Transform::Point::CU);
}

GameObject* RightBarConstructor::CreateComponentPage(Component* comp) {
	ClassData data = comp->GetClassData();

	GameObject& compPage = GameObject::Create();
	compPage.transform->SetWidth(gameObject->transform->GetWidth());
	compPage.transform->SetAnchor(0, 0, 1, 0);

	compPage.AddComponent<Image>()->SetColor(RGBA::Random());

	auto cglg = compPage.AddComponent<VerticalLayoutGroup>();
	cglg->SetSettings(VerticalLayoutGroup::ACAS);
	cglg->SetAlignment(Transform::Point::LU);
	cglg->SetAdaptiveHeight(true);

	auto& top_bar = GameObject::Create();
	auto* top_bar_comp = top_bar.AddComponent<TopBar>();
	top_bar.transform->SetSize({ gameObject->transform->GetWidth(), 25 });
	top_bar_comp->SetText(std::wstring(data.name.begin(), data.name.end()));
	top_bar_comp->child_toggle->GetComponent<Toggle>()->SetSelect(comp->GetActive());
	top_bar_comp->child_toggle->GetComponent<Toggle>()->SetCallbackOnValueChanged(
		[comp](Toggle* t)
		{
			comp->SetActive(t->GetSelect());

		}
	);
	top_bar_comp->del_btn->GetComponent<Button>()->SetCallbackOnPress(
		[comp, this](Button* t, MouseButton)
		{
			auto go = comp->gameObject;
			update_functions.erase(comp->GetHash());
			comp->gameObject->DeleteComponent(comp);
			isUpdated = true;
		}
	);
	update_functions[comp->GetHash()].push_back([comp, top_bar_comp]()
		{
			top_bar_comp->child_toggle->GetComponent<Toggle>()->SetSelect(comp->GetActive());
		}
	);
	top_bar.SetParent(compPage);

	for (auto u : data.sequence) {
		CreateVariablePage(comp, &compPage, u, comp);
	}

	return &compPage;
}

template<class T>
auto CreateSimple(GameObject* variable_setter, VarData const& var, Component* comp, TypeBase* tb, std::function<T(std::wstring)> func, std::function<std::wstring(T)> format, bool grab, GameObject* variable_text, std::function<bool(T,float)> test, float koeff) {
	auto& vec_x = GameObject::Create();
	vec_x.SetParent(variable_setter);
	vec_x.transform->SetSize(variable_setter->transform->GetSize());
	vec_x.transform->SetLocalPosition({ 0,0 }, Transform::Point::LC, Transform::Point::LC);
	vec_x.transform->SetAnchor(0, 0, 0, 1);

	auto if_x = vec_x.AddComponent<InputField>();
	if_x->SetAlignment(Text::AlignmentHorizontal::Left);

	auto func_set = var.set;
	auto func_get = var.get;

	if_x->SetCallbackOnTextChanged([func_set, func_get, func, comp, tb](InputField* s)
		{
			std::wstring val = s->GetText();
			T ptr;

			if (val.empty()) {
				ptr = 0;
			}
			else {
				try {
					ptr = func(val);
				}
				catch (std::exception e) {
					ptr = 0;
				}
			}
			func_set(tb, &ptr);

			IEventOnEditable::CallOnEditable(comp->gameObject, false, IEventOnEditable::Both);
		}
	);
	if (grab) {
		auto hg_x = variable_text->AddComponent<HorizontalGrab>();
		hg_x->SetOnMove([var, if_x, format, koeff, test, comp, tb](HorizontalGrab*, float delta)
			{
				if (!int(delta)) return;
				delta *= koeff;

				T val = *(T*)var.get(tb);
				if (!test(val, delta)) return;
				
				val += delta;
				var.set(tb, &val);
				std::wstring ws_x = format(val);
				if_x->SetText(ws_x);
				if_x->UnSelect();
				IEventOnEditable::CallOnEditable(comp->gameObject, false, IEventOnEditable::Both);
			}
		);
	}

	return [func_get, if_x, format, tb]()
		{
			T ptr = *(T*)func_get(tb);

			std::wstring ws_x = format(ptr);
			if (!if_x->IsSelected())
				if_x->SetText(ws_x);
		}
	;
}

void RightBarConstructor::CreateVariablePage(Component* comp, GameObject* page, VarData const& var, TypeBase* tb, float tab) {
	GameObject& line = GameObject::Create();
	line.transform->SetWidth(page->transform->GetWidth()-tab);
	line.transform->SetAnchor(0, 0, 1, 0);
	auto cglg = line.AddComponent<VerticalLayoutGroup>();
	cglg->SetSettings(VerticalLayoutGroup::ACAS);
	cglg->SetAlignment(Transform::Point::LU);
	cglg->SetAdaptiveHeight(true);


	GameObject& variable_text = GameObject::Create();
	variable_text.SetParent(line);
	variable_text.transform->SetWidth(line.transform->GetWidth() / 2);
	variable_text.transform->SetHeight(30);
	variable_text.transform->SetLocalX(0, Transform::Point::LU, Transform::Point::LU);
	variable_text.transform->SetAnchor(0, 0, 0.5, 0);

	auto txt = variable_text.AddComponent<Text>();
	txt->SetText(std::wstring(var.name.begin(), var.name.end()));
	txt->SetCharacterSize(25);
	txt->SetMarginLeft(tab);
	txt->SetTextFillColor(RGBA::White);
	txt->SetAlignment(Text::AlignmentHorizontal::Left);
	txt->SetAlignment(Text::AlignmentVertical::Center);


	line.SetParent(page);

	if (var.type != SupportedTypes::None) {
		GameObject& variable_setter = GameObject::Create();
		variable_setter.SetParent(line);
		variable_setter.transform->SetSize({ line.transform->GetWidth() / 2, 30 }, Transform::Point::LU);
		variable_setter.transform->SetLocalPosition({ 0, 5 }, Transform::Point::LU, Transform::Point::CU);
		variable_setter.transform->SetAnchor(0.5, 0, 1, 0);
		//////////////////////////////

		switch (var.type)
		{
		case SupportedTypes::Int8:
		{
			update_functions[comp->GetHash()].push_back(
				CreateSimple<int8_t>(
					&variable_setter,
					var,
					comp,
					tb,
					[](std::wstring s) {return (int8_t)std::stoi(s); },
					[](int8_t s) {return std::format(L"{}", s); },
					true,
					&variable_text,
					[](int8_t s, float delta) {return true; },
					1.f
				)
			);
		}
			break;
		case SupportedTypes::Int16:
		{
			update_functions[comp->GetHash()].push_back(
				CreateSimple<int16_t>(
					&variable_setter,
					var,
					comp,
					tb,
					[](std::wstring s) {return (int16_t)std::stoi(s); },
					[](int16_t s) {return std::format(L"{}", s); },
					true,
					&variable_text,
					[](int16_t s, float delta) {return true; },
					1.f
				)
			);
		}
			break;
		case SupportedTypes::Int32:
		{
			update_functions[comp->GetHash()].push_back(
				CreateSimple<int32_t>(
					&variable_setter,
					var,
					comp,
					tb,
					[](std::wstring s) {return std::stoi(s); },
					[](int32_t s) {return std::format(L"{}", s); },
					true,
					&variable_text,
					[](int32_t s, float delta) {return true; },
					1.f
				)
			);
		}
			break;
		case SupportedTypes::Int64:
		{
			update_functions[comp->GetHash()].push_back(
				CreateSimple<int64_t>(
					&variable_setter,
					var,
					comp,
					tb,
					[](std::wstring s) {return std::stoll(s); },
					[](int64_t s) {return std::format(L"{}", s); },
					true,
					&variable_text,
					[](int64_t s, float delta) {return true; },
					1.f
				)
			);
		}
			break;
		case SupportedTypes::Uint8:
		{
			update_functions[comp->GetHash()].push_back(
				CreateSimple<uint8_t>(
					&variable_setter,
					var,
					comp,
					tb,
					[](std::wstring s) {return (uint8_t)std::stoul(s); },
					[](uint8_t s) {return std::format(L"{}", s); },
					true,
					&variable_text,
					[](uint8_t s, float delta) {return s >= -delta; },
					1.f
				)
			);
		}
			break;
		case SupportedTypes::Uint16:
		{
			update_functions[comp->GetHash()].push_back(
				CreateSimple<uint16_t>(
					&variable_setter,
					var,
					comp,
					tb,
					[](std::wstring s) {return (uint16_t)std::stoul(s); },
					[](uint16_t s) {return std::format(L"{}", s); },
					true,
					&variable_text,
					[](uint16_t s, float delta) {return s >= -delta; },
					1.f
				)
			);
		}
			break;
		case SupportedTypes::Uint32:
		{
			update_functions[comp->GetHash()].push_back(
				CreateSimple<uint32_t>(
					&variable_setter,
					var,
					comp,
					tb,
					[](std::wstring s) {return (uint32_t)std::stoul(s); },
					[](uint32_t s) {return std::format(L"{}", s); },
					true,
					& variable_text,
					[](uint32_t s, float delta) {return s >= -delta; },
					1.f
				)
			);
		}
			break;
		case SupportedTypes::Uint64:
		{
			update_functions[comp->GetHash()].push_back(
				CreateSimple<uint64_t>(
					&variable_setter, 
					var, 
					comp,
					tb,
					[](std::wstring s) {return stoull(s); }, 
					[](uint64_t s) {return std::format(L"{}", s); }, 
					true, 
					&variable_text,
					[](uint64_t s, float delta) {return s >= -delta; }, 
					1.f
				)
			);
		}
			break;
		case SupportedTypes::Float:
		{
			update_functions[comp->GetHash()].push_back(
				CreateSimple<float>(
					&variable_setter,
					var,
					comp,
					tb,
					[](std::wstring s) {return stof(s); },
					[](float s) {return std::format(L"{:.2f}", s); },
					true,
					&variable_text,
					[](float s, float delta) {return true; },
					1.f/32
				)
			);
		}
			break;
		case SupportedTypes::String:
		{
			variable_setter.transform->SetSize({ page->transform->GetWidth() * 0.45f, 30 }, Transform::Point::LU);
			auto sld1 = variable_setter.AddComponent<InputField>();

			sld1->SetAlignment(Text::AlignmentHorizontal::Left);

			auto func_set = var.set;
			auto func_get = var.get;

			sld1->SetCallbackOnTextChanged([func_set, comp, tb](InputField* s)
				{
					std::wstring val = s->GetText();
					std::string str(val.begin(), val.end());
					func_set(tb, &str);
					IEventOnEditable::CallOnEditable(comp->gameObject, false, IEventOnEditable::Both);
				}
			);
			update_functions[comp->GetHash()].push_back([func_get, sld1, tb]()
				{
					std::string txt = *(std::string*)func_get(tb);
					sld1->SetText(std::wstring(txt.begin(), txt.end()));
				}
			);
		}
			break;
		case SupportedTypes::Wstring:
		{
			variable_setter.transform->SetSize({ page->transform->GetWidth() * 0.45f, 30 }, Transform::Point::LU);
			auto sld1 = variable_setter.AddComponent<InputField>();

			auto func_set = var.set;
			auto func_get = var.get;

			sld1->SetCallbackOnTextChanged([func_set, comp, tb](InputField* s)
				{
					std::wstring val = s->GetText();
					func_set(tb, &val);
					IEventOnEditable::CallOnEditable(comp->gameObject, false, IEventOnEditable::Both);
				}
			);
			update_functions[comp->GetHash()].push_back([func_get, sld1, tb]()
				{
					std::wstring txt = *(std::wstring*)func_get(tb);
					sld1->SetText(txt);
				}
			);
		}
			break;
		case SupportedTypes::Char:
			break;
		case SupportedTypes::Wchar:
			break;
		case SupportedTypes::Vector2:
		{
			line.transform->SetHeight(55, Transform::Point::LU);

			variable_setter.transform->SetSize({ page->transform->GetWidth(), 30 }, Transform::Point::LU);
			variable_setter.transform->SetLocalPosition({ 0, 5 }, Transform::Point::LU, Transform::Point::LU);

			auto &vars = GameObject::Create();
			vars.SetParent(line);
			vars.transform->SetSize({ page->transform->GetWidth()-tab-20, 30 });
			vars.transform->SetLocalPosition({ 0, 0 }, Transform::Point::RD, Transform::Point::RD);

			auto &vec_x_name = GameObject::Create();
			auto &vec_y_name = GameObject::Create();
			auto &vec_x = GameObject::Create();
			auto &vec_y = GameObject::Create();

			vec_x_name.SetParent(vars);
			vec_y_name.SetParent(vars);
			vec_x.SetParent(vars);
			vec_y.SetParent(vars);

			vec_x_name.transform->SetSize({ vars.transform->GetWidth() / 6, vars.transform->GetHeight() });
			vec_y_name.transform->SetSize({ vars.transform->GetWidth() / 6, vars.transform->GetHeight() });
			vec_x.transform->SetSize({ vars.transform->GetWidth() / 3, vars.transform->GetHeight() });
			vec_y.transform->SetSize({ vars.transform->GetWidth() / 3, vars.transform->GetHeight() });

			vec_x_name.transform->SetLocalPosition({ 0,0 }, Transform::Point::LC, Transform::Point::LC);
			vec_y_name.transform->SetLocalPosition({ 0,0 }, Transform::Point::LC, Transform::Point::CC);
			vec_x.transform->SetLocalPosition({ 0,0 }, Transform::Point::RC, Transform::Point::CC);
			vec_y.transform->SetLocalPosition({ 0,0 }, Transform::Point::RC, Transform::Point::RC);

			vec_x_name.transform->SetAnchor(0, 0, 0, 1);
			vec_y_name.transform->SetAnchor(1, 0, 1, 1);
			vec_x.transform->SetAnchor(0, 0, 0, 1);
			vec_y.transform->SetAnchor(1, 0, 1, 1);

			auto txt_x_name = vec_x_name.AddComponent<Text>();
			auto txt_y_name = vec_y_name.AddComponent<Text>();
			txt_x_name->SetText(L"X");
			txt_y_name->SetText(L"Y");

			txt_x_name->SetAlignment(Text::AlignmentHorizontal::Left);
			txt_y_name->SetAlignment(Text::AlignmentHorizontal::Left);

			auto if_x = vec_x.AddComponent<InputField>();
			auto if_y = vec_y.AddComponent<InputField>();

			auto hg_x = vec_x_name.AddComponent<HorizontalGrab>();
			auto hg_y = vec_y_name.AddComponent<HorizontalGrab>();


			if_x->SetAlignment(Text::AlignmentHorizontal::Left);
			if_y->SetAlignment(Text::AlignmentHorizontal::Left);

			auto func_set = var.set;
			auto func_get = var.get;

			hg_x->SetOnMove(
				[func_get, func_set, if_x, tb](HorizontalGrab*, float delta)
				{
					if (std::abs(delta) < .000001f) return;
					Vector2 val = *(Vector2*)func_get(tb);
					val.x += delta;
					func_set(tb, &val);
					std::wstring ws_x = std::format(L"{:.2f}", val.x);
					if_x->SetText(ws_x);
					if_x->UnSelect();
				}
			);
			
			hg_y->SetOnMove(
				[func_get, func_set, if_y, tb](HorizontalGrab*, float delta)
				{
					if (std::abs(delta) < .000001f) return;
					Vector2 val = *(Vector2*)func_get(tb);
					val.y += delta;
					func_set(tb, &val);
					std::wstring ws_y = std::format(L"{:.2f}", val.y);
					if_y->SetText(ws_y);
					if_y->UnSelect();
				}
			);

			if_x->SetCallbackOnTextChanged([func_set, func_get, comp, tb](InputField* s)
				{
					Vector2 ptr = *(Vector2*)func_get(tb);
					std::wstring val = s->GetText();
					
					if (val.empty()) {
						ptr.x = 0;
					}
					else {
						try {
							ptr.x = std::stof(val);
						}
						catch (std::exception e) {
							ptr.x = 0;
						}
					}
					func_set(tb, &ptr);

					IEventOnEditable::CallOnEditable(comp->gameObject, false, IEventOnEditable::Both);
				}
			);
			if_y->SetCallbackOnTextChanged([func_set, func_get, comp, tb](InputField* s)
				{
					Vector2 ptr = *(Vector2*)func_get(tb);
					std::wstring val = s->GetText();

					if (val.empty()) {
						ptr.y = 0;
					}
					else {
						try {
							ptr.y = std::stof(val);
						}
						catch (std::exception) {
							ptr.y = 0;
						}
					}
					func_set(tb, &ptr);

					IEventOnEditable::CallOnEditable(comp->gameObject, false, IEventOnEditable::Both);
				}
			);
			update_functions[comp->GetHash()].push_back([func_get, if_x, if_y, tb]()
				{
					Vector2 ptr = *(Vector2*)func_get(tb);
				
					std::wstring ws_x = std::format(L"{:.2f}", ptr.x);
					std::wstring ws_y = std::format(L"{:.2f}", ptr.y);
					if(!if_x->IsSelected())
						if_x->SetText(ws_x);
					if(!if_y->IsSelected())
						if_y->SetText(ws_y);
				}
			);
		}
			break;
		case SupportedTypes::RGBA:
		{
			line.transform->SetHeight(15+20+80, Transform::Point::LU);

			variable_setter.transform->SetSize({ 80, 80 });
			variable_setter.transform->SetLocalPosition({ tab+20, -5 }, Transform::Point::LD, Transform::Point::LD);
			
			auto rgbas = variable_setter.AddComponent<RGBASelecter>();

			auto func_set = var.set;
			auto func_get = var.get;

			rgbas->SetOnSelect(
				[func_set, tb](RGBASelecter*, RGBA col)
				{
					func_set(tb, &col);
				}
			);

			//auto& vars = GameObject::Create();
			//vars.SetParent(line);
			//vars.transform->SetSize({ page->transform->GetWidth() - tab, 20 });
			//vars.transform->SetLocalPosition({ 0, -5 }, Transform::Point::RD, Transform::Point::RD);

			
		}
			break;
		case SupportedTypes::HSVA:
			break;
		case SupportedTypes::Bool:
		{
			variable_setter.transform->SetSize({ 25, 25 }, Transform::Point::LU);
			auto img = variable_setter.AddComponent<Image>();
			auto sld1 = variable_setter.AddComponent<Toggle>();
			img->SetColor(sld1->GetDisabledColor());

			auto func_set = var.set;
			auto func_get = var.get;

			sld1->SetCallbackOnValueChanged([func_set, comp, tb](Toggle* s)
				{
					bool val = s->GetSelect();
					func_set(tb, &val);
					IEventOnEditable::CallOnEditable(comp->gameObject, false, IEventOnEditable::Both);
				}
			);
			update_functions[comp->GetHash()].push_back(
				[func_get, sld1, tb]()
				{
					void* ptr = func_get(tb);
					sld1->SetSelect(*(bool*)ptr);
				}
			);
		}
			break;
		case SupportedTypes::Enum:
		{
			variable_setter.transform->SetSize({ page->transform->GetWidth() * 0.5f, 20 }, Transform::Point::LU);

			auto dd = variable_setter.AddComponent<DropDown>();

			auto func_set = var.set;
			auto func_get = var.get;
			auto func_enum = var.enumData;

			dd->Create(func_enum().enumValues);

			dd->SetCallbackOnSelect(
				[func_set, tb](DropDown*, size_t i)
				{
					func_set(tb, &i);
				}
			
			);

			update_functions[comp->GetHash()].push_back(
				[func_get, func_enum, dd, tb]()
				{
					size_t txt = *(size_t*)func_get(tb);
					dd->Select(txt);
				}
			);
		}
			break;
		case SupportedTypes::GameObject:
		{
			variable_setter.transform->SetSize({ page->transform->GetWidth() * 0.45f, 30 }, Transform::Point::LU);
			auto sld1 = variable_setter.AddComponent<Text>();

			sld1->SetAlignment(Text::AlignmentHorizontal::Left);

			auto func_set = var.set;
			auto func_get = var.get;

			//sld1->SetCallbackOnTextChanged([func_set, comp, tb](InputField* s)
			//	{
			//		std::wstring val = s->GetText();
			//		std::string str(val.begin(), val.end());
			//		func_set(tb, &str);
			//		IEventOnEditable::CallOnEditable(comp->gameObject, false, IEventOnEditable::Both);
			//	}
			//);
			update_functions[comp->GetHash()].push_back([func_get, sld1, tb]()
				{
					GameObject* go = *(GameObject**)func_get(tb);
					if(go)
						sld1->SetText(std::to_wstring(go->GetId()) + L":" + go->GetName());
					else
						sld1->SetText(L"None");
				}
			);
		}
		break;
		case SupportedTypes::Component:
		{
			variable_setter.transform->SetSize({ page->transform->GetWidth() * 0.45f, 30 }, Transform::Point::LU);
			auto sld1 = variable_setter.AddComponent<Text>();

			sld1->SetAlignment(Text::AlignmentHorizontal::Left);

			auto func_set = var.set;
			auto func_get = var.get;

			//sld1->SetCallbackOnTextChanged([func_set, comp, tb](InputField* s)
			//	{
			//		std::wstring val = s->GetText();
			//		std::string str(val.begin(), val.end());
			//		func_set(tb, &str);
			//		IEventOnEditable::CallOnEditable(comp->gameObject, false, IEventOnEditable::Both);
			//	}
			//);
			update_functions[comp->GetHash()].push_back([func_get, sld1, tb]()
				{
					Component* go = *(Component**)func_get(tb);
					if (go) {
						std::string txt = go->GetClassName();
						sld1->SetText(std::to_wstring(go->GetId()) + L":" + std::wstring(txt.begin(), txt.end()));
					}
					else
						sld1->SetText(L"None");
				}
			);
		}
		break;
		}

		//////////////////////////////
		
	}
	else {
		TypeBase* new_tb = (TypeBase*)var.get(tb);
		ClassData& data = new_tb->GetClassData(); 
		if (data.name != "none") {
			for (auto& u : data.sequence) {
				CreateVariablePage(comp, page, u, new_tb, tab + 20);
			}
		}
	}

}

void RightBarConstructor::OnCreate() {
	gameObject->transform->SetSize({ 100,100 });
	auto mask = gameObject->AddComponent<Mask>();
	mask->SetPadding(0, 0, 0, 0);

	scrollList = &GameObject::Create(L"ScrollList");
	scrollList->SetParent(gameObject);
	scrollList->AddComponent<Scroll>();
	scrollList->transform->SetWidth(100);
	scrollList->transform->SetLocalY(0, Transform::Point::LU, Transform::Point::LU);
	scrollList->transform->SetAnchor(0, 0, 1, 0);

	auto cglg = scrollList->AddComponent<VerticalLayoutGroup>();
	cglg->SetSettings(VerticalLayoutGroup::ACAS);
	cglg->SetAlignment(Transform::Point::CU);
	cglg->SetAdaptiveHeight(true);
}

void RightBarConstructor::FixedUpdate10FPS() {
	if (isUpdated) {
		isUpdated = false;
		Create(selected);
	}

	for (auto u : update_functions) {
		for (auto i : u.second) {
			i();
		}
	}
}

void RightBarConstructor::Reload()
{
	Clear();
	Create(selected);
}






void LeftBarConstructor::OnCreate() {
	gameObject->transform->SetSize({ 100,100 });
	auto mask = gameObject->AddComponent<Mask>();
	mask->SetPadding(0, 0, 0, 0);

	scrollList = &GameObject::Create(L"ScrollList1");
	scrollList->SetParent(gameObject);
	scrollList->AddComponent<Scroll>();
	scrollList->transform->SetWidth(100);
	scrollList->transform->SetLocalY(0, Transform::Point::LU, Transform::Point::LU);
	scrollList->transform->SetAnchor(0, 0, 1, 0);

	auto cglg = scrollList->AddComponent<VerticalLayoutGroup>();
	cglg->SetSettings(VerticalLayoutGroup::ACAS);
	cglg->SetAlignment(Transform::Point::LU);
	cglg->SetShift(5);
	cglg->SetAdaptiveHeight(true);
}

void LeftBarConstructor::FixedUpdate1FPS() {
	scrollList->DeleteChildrens();
	if (GameObject::FindByName(L"GameWindow")) {
		for (auto u : GameObject::FindByName(L"GameWindow")->GetChildrens()) {
			RecursiveCreate(u, 5, true);
		}
	scrollList->GetComponent<VerticalLayoutGroup>()->OnEditable(IEventOnEditable::Both);
	}
}

void LeftBarConstructor::RecursiveCreate(GameObject* go, float margin, bool active_tree) {

	GameObject& title = GameObject::Create();
	title.transform->SetWidth(gameObject->transform->GetWidth());
	title.transform->SetHeight(30);
	title.transform->SetAnchor(0, 0, 1, 0);

	auto img = title.AddComponent<Image>();
	img->SetColor(RGBA::Transparent);

	auto txt = title.AddComponent<Text>();
	txt->SetText(go->GetName());
	txt->SetCharacterSize(25);
	txt->SetMarginLeft(margin);

	if (go->GetActive()) {
		if (active_tree) {
			txt->SetTextFillColor(RGBA::White);
		}
		else {
			txt->SetTextFillColor(RGBA(127, 127, 127));
		}
	}
	else { // isActive == false
		txt->SetTextFillColor(RGBA(200, 70, 70));
	}

	txt->SetAlignment(Text::AlignmentHorizontal::Left);
	txt->SetAlignment(Text::AlignmentVertical::Center);

	auto btn = title.AddComponent<Button>();
	btn->SetNormalColor(RGBA::Transparent);
	btn->SetCallbackOnRelease(
		[go](Button*, MouseButton mb) {
			if (mb == MouseButton::Left) {
				GameObject::FindByName(L"RightBar")->GetComponent<RightBarConstructor>()->Create(go);
				LeftBarConstructor::selected = go;
			}
		}
	);

	title.SetParent(scrollList);

	for (auto u : go->GetChildrens()) {
		RecursiveCreate(u, margin + 10, active_tree && go->GetActive());
	}

}





void RGBASelecter::OnCreate()
{
	auto img = gameObject->AddComponent<Image>();
	img->SetVertexColor(0, RGBA::Black);
	img->SetVertexColor(1, RGBA::Green);
	img->SetVertexColor(2, RGBA(0,255,255));
	img->SetVertexColor(3, RGBA::Blue);
}

void RGBASelecter::OnMousePressObject(MouseButton)
{
	Vector2 p = SuperMouse::MappedPos();
	p -= gameObject->transform->GetGlobalPosition(Transform::Point::LU);
	Vector2 s = gameObject->transform->GetSize();
	p.MultiplyTermWise({1.f/s.x, 1.f/s.y});

	RGBA rgba{0,uint8_t(255*p.x),uint8_t(255*p.y)};
	for (auto u : FOnSelect) {
		u(this, rgba);
	}
}

void RGBASelecter::OnMouseGrabObject(GrabData)
{
	if (gameObject->transform->Contains(SuperMouse::MappedPos())) {
		OnMousePressObject(MouseButton::Left);
	}
}

void RGBASelecter::SetOnSelect(std::function<void(RGBASelecter*, RGBA)> f)
{
	FOnSelect.push_back(f);
}

void HorizontalGrab::OnMouseEnterObject()
{
	Windower::SetMouseCursor(MouseCursor::Horizontal);
}

void HorizontalGrab::OnMouseLeaveObject()
{
	if (isGrabbed) return;
	Windower::SetMouseCursor(MouseCursor::Default);
}

void HorizontalGrab::OnMouseRelease(MouseButton)
{
	if (!isGrabbed) return;
	Windower::SetMouseCursor(MouseCursor::Default);
	isGrabbed = false;
}






void RightBarConstructor2::OnCreate()
{
	gameObject->transform->SetSize({ 100,500 });
	gameObject->AddComponent<Mask>();

	Page = &GameObject::Create(L"ScrollList");
	Page->SetParent(gameObject);
	Page->AddComponent<Mask>();
	Page->AddComponent<Scroll>();
	Page->transform->SetWidth(90);
	Page->transform->SetLocalPosition({ 0,0 }, Transform::Point::LU, Transform::Point::LU);
	Page->transform->SetAnchor(0, 0, 1, 0);


	auto cglg = Page->AddComponent<VerticalLayoutGroup>();
	cglg->SetSettings(VerticalLayoutGroup::ACFS);
	cglg->SetAlignment(Transform::Point::LU);


	Top = &GameObject::Create();
	Top->SetParent(Page);
	Top->AddComponent<Image>()->SetColor(RGBA::Cyan);
	Top->transform->SetSize({90,50});
	Top->transform->SetAnchor(0, 0, 1, 0);

	Top_Active = &GameObject::Create();
	Top_Active->SetParent(Top);
	Top_Active->AddComponent<Image>()->SetColor(RGBA::Cyan);
	Top_Active->AddComponent<Toggle>()->SetSelect(true);
	Top_Active->transform->SetSize({ 40,40 });
	Top_Active->transform->SetLocalPosition({ 5,5 }, Transform::Point::LU, Transform::Point::LU);
	Top_Active->transform->SetAnchor(0, 0, 0, 0);

	Top_GOName = &GameObject::Create();
	Top_GOName->SetParent(Top);
	Top_GOName->AddComponent<Image>()->SetColor({0,0,0,50});
	auto inpf = Top_GOName->AddComponent<InputField>();
	inpf->SetAlignment(Text::AlignmentHorizontal::Left);
	inpf->SetHorizontalOverflow(Text::HorizontalOverflow::Wrapping);
	inpf->SetVerticalOverflow(Text::VerticalOverflow::Overflow);
	inpf->SetMargin(5, 0, 0, 5);
	Top_GOName->transform->SetSize({ -10,40 });
	Top_GOName->transform->SetLocalPosition({ 50,5 }, Transform::Point::LU, Transform::Point::LU);
	Top_GOName->transform->SetAnchor(0, 0, 1, 0);

	Top_Settings = &GameObject::Create();
	Top_Settings->SetParent(Top);
	Top_Settings->AddComponent<Image>()->SetColor(RGBA::Cyan);
	Top_Settings->AddComponent<Button>();
	Top_Settings->transform->SetSize({ 40,40 });
	Top_Settings->transform->SetLocalPosition({ -5,5 }, Transform::Point::RU, Transform::Point::RU);
	Top_Settings->transform->SetAnchor(1, 0, 1, 0);

	Top_Active->GetComponent<Toggle>()->SetCallbackOnValueChanged(
		[this](Toggle* t)
		{
			if (selected) {
				selected->SetActive(t->GetSelect());
			}
		}
	);
	Top_GOName->GetComponent<InputField>()->SetCallbackOnTextSet(
		[this](InputField* t)
		{
			if (selected) {
				selected->SetName(t->GetText());
			}
		}
	);
	update_functions[0].push_back(
		[this]()
		{
			if (selected) {
				Top_Active->GetComponent<Toggle>()->SetSelect(selected->GetActive());
				if(!Top_GOName->GetComponent<InputField>()->IsSelected())
					Top_GOName->GetComponent<InputField>()->SetText(selected->GetName());
			}
		}
	);


	ComponentList = &GameObject::Create();
	ComponentList->SetParent(Page);
	ComponentList->AddComponent<Image>()->SetColor(RGBA::Amber);
	ComponentList->transform->SetWidth(90);
	ComponentList->transform->SetAnchor(0, 0, 1, 0);
	auto ccglg = ComponentList->AddComponent<VerticalLayoutGroup>();
	cglg->SetSettings(VerticalLayoutGroup::ACFS);
	cglg->SetAlignment(Transform::Point::LU);

	Bottom = &GameObject::Create();
	Bottom->SetParent(Page);
	Bottom->AddComponent<Image>()->SetColor(RGBA::Azure);
	auto dd = Bottom->AddComponent<DropDown>();
	std::map<size_t, std::string> m;
	for (auto u : GetClassesData()) {
		if (u.second->isVisible) {
			m[u.first] = u.second->name;
		}
	}
	dd->Create(m);
	dd->SetCallbackOnSelect(
		[this](DropDown*, size_t i)
		{
			if (selected->HasComponent(i)) return;

			selected->AddComponent(i);
			AddComponent(selected->GetComponent(i));
		}
	);
	Bottom->transform->SetSize({ 90,50 });
	Bottom->transform->SetAnchor(0, 0, 1, 0);

	VerticalScroll = &GameObject::Create();
	VerticalScroll->SetParent(gameObject);
	VerticalScroll->AddComponent<Image>()->SetColor(RGBA::Magenta);
	VerticalScroll->transform->SetSize({ 10,500 });
	VerticalScroll->transform->SetLocalPosition({ 0,0 }, Transform::Point::RU, Transform::Point::RU);
	VerticalScroll->transform->SetAnchor(1, 0, 1, 1);

	Page->SetActive(false);
	VerticalScroll->SetActive(false);
}

void RightBarConstructor2::FixedUpdate10FPS()
{
	for (auto u : update_functions) {
		for (auto i : u.second) {
			i();
		}
	}
}

void RightBarConstructor2::Create(GameObject* go)
{
	if (!Page->GetActive()) {
		Page->SetActive(true);
		VerticalScroll->SetActive(true);
		IEventOnEditable::CallOnEditable(gameObject, true);
	}
	Page->transform->SetLocalPosition({ 0,0 }, Transform::Point::LU, Transform::Point::LU);
	
	Clear();
	selected = go;
	UpdateGameObjectBar();

	for (auto u : selected->GetComponents()) {
		AddComponent(u);
	}
}

void RightBarConstructor2::Clear()
{
	update_functions.erase(++update_functions.begin(), update_functions.end());
	ComponentList->DeleteChildrens();
}

void RightBarConstructor2::UpdateGameObjectBar()
{
	Top_Active->GetComponent<Toggle>()->SetSelect(selected->GetActive());
	Top_GOName->GetComponent<InputField>()->SetText(selected->GetName());
}

void RightBarConstructor2::AddComponent(Component* comp)
{
	auto ComponentPage = &GameObject::Create();
	List[comp->GetHash()] = ComponentPage;
	ComponentPage->SetParent(ComponentList);
	ComponentPage->transform->SetWidth(ComponentList->transform->GetWidth());
	ComponentPage->transform->SetAnchor(0, 0, 1, 0);
	auto cglg = ComponentPage->AddComponent<VerticalLayoutGroup>();
	cglg->SetSettings(VerticalLayoutGroup::ACFS);
	cglg->SetAlignment(Transform::Point::LU);

	auto CompBar = CreateComponentBar(comp, ComponentPage);

	auto CompBlock = CreateComponentBlock(comp);
	CompBlock->SetParent(ComponentPage);
}

void RightBarConstructor2::DelComponent(size_t hash)
{
	update_functions.erase(hash);
	List[hash]->Delete();
	List.erase(hash);
	IEventOnEditable::CallOnEditable(ComponentList);
}

GameObject* RightBarConstructor2::CreateComponentBar(Component* comp, GameObject* go)
{
	auto bar = &GameObject::Create();
	bar->SetParent(go);
	bar->transform->SetSize({ 90,50 });
	bar->transform->SetAnchor(0, 0, 1, 0);
	bar->AddComponent<Image>();

	auto bar_Active = &GameObject::Create();
	bar_Active->SetParent(bar);
	bar_Active->AddComponent<Image>()->SetColor(RGBA::Cyan);
	bar_Active->AddComponent<Toggle>()->SetSelect(true);
	bar_Active->transform->SetSize({ 40,40 });
	bar_Active->transform->SetLocalPosition({ 5,5 }, Transform::Point::LU, Transform::Point::LU);
	bar_Active->transform->SetAnchor(0, 0, 0, 0);

	auto bar_GOName = &GameObject::Create();
	bar_GOName->SetParent(bar);
	bar_GOName->AddComponent<Image>()->SetColor({ 0,0,0,50 });
	auto inpf = bar_GOName->AddComponent<Text>();
	inpf->SetAlignment(Text::AlignmentHorizontal::Left);
	inpf->SetHorizontalOverflow(Text::HorizontalOverflow::Wrapping);
	inpf->SetVerticalOverflow(Text::VerticalOverflow::Overflow);
	inpf->SetMargin(5, 0, 0, 5);
	bar_GOName->transform->SetSize({ -10,40 });
	bar_GOName->transform->SetLocalPosition({ 50,5 }, Transform::Point::LU, Transform::Point::LU);
	bar_GOName->transform->SetAnchor(0, 0, 1, 0);

	auto bar_Settings = &GameObject::Create();
	bar_Settings->SetParent(bar);
	bar_Settings->AddComponent<Image>()->SetColor(RGBA::Cyan);
	bar_Settings->AddComponent<Button>();
	bar_Settings->transform->SetSize({ 40,40 });
	bar_Settings->transform->SetLocalPosition({ -5,5 }, Transform::Point::RU, Transform::Point::RU);
	bar_Settings->transform->SetAnchor(1, 0, 1, 0);

	bar_Active->GetComponent<Toggle>()->SetCallbackOnValueChanged(
		[comp](Toggle* t)
		{
			comp->SetActive(t->GetSelect());
		}
	);
	bar_Settings->GetComponent<Button>()->SetCallbackOnPress(
		[this, comp](Button*, MouseButton)
		{
			if (dynamic_cast<Transform*>(comp)) return;

			DelComponent(comp->GetHash());
			comp->gameObject->DeleteComponent(comp);
		}
	);
	update_functions[comp->GetHash()].push_back(
		[bar_Active, comp]()
		{
			bar_Active->GetComponent<Toggle>()->SetSelect(comp->GetActive());
		}
	);
	bar->transform->SetWidth(ComponentList->transform->GetWidth());
	return bar;
}

GameObject* RightBarConstructor2::CreateComponentBlock(Component* comp)
{
	auto block = &GameObject::Create();
	return block;
}







#include <nlohmann/json.hpp>
#include <fstream>
using json = nlohmann::json;

std::string w2s(std::wstring const& ws) {
	return std::string(ws.begin(), ws.end());
}
std::wstring s2w(std::string const& s) {
	return std::wstring(s.begin(), s.end());
}

json RecursiveCreate(GameObject* go) {
	json js;
	
	js["Components"] = json::object();
	js["Childrens"] = json::object();
	js["IsActive"] = go->GetActive();
	js["Id"] = go->GetId();

	for (auto u : go->GetComponents()) {
		js["Components"][std::to_string(u->GetHash())] = u->Serialize();
		js["Components"][std::to_string(u->GetHash())]["Id"] = u->GetId();
	}

	for (auto u : go->GetChildrens()) {
		js["Childrens"][w2s(u->GetName())] = RecursiveCreate(u);
	}

	return js;
}
json __RecursiveCreate(GameObject* go) {
	json js;

	for (auto u : go->GetChildrens()) {
		js["Root"][w2s(u->GetName())] = RecursiveCreate(u);
	}

	return js;
}

void RecursiveLoad(GameObject* root, std::string name, json js) {
	//std::cout << name /*<< ' ' << js*/ << '\n' << '\n';
	GameObject& newgo = GameObject::Create(s2w(name));
	newgo.SetParent(root);
	newgo.SetActive(js["IsActive"]);
	newgo.SetId(js["Id"]);

	// Добавление компонентов
	for (auto comp : js["Components"].items()) {
		Component* c = newgo.AddComponent(std::stoull(comp.key()));
		c->SetId(comp.value()["Id"]);
	}

	// Вход в рекурсию
	for (auto u : js["Childrens"].items()) {
		RecursiveLoad(&newgo, u.key(), u.value());
	}

	// десериализация при обратном ходе рекурсии
	for (auto comp : newgo.GetComponents()) {
		comp->DeSerialize(js["Components"][std::to_string(comp->GetHash())]);
	}
}

void __RecursiveLoad(json js) {
	for (auto u : js["Root"].items()) {
		RecursiveLoad(GameObject::FindByName(L"GameWindow"), u.key(), u.value());
	}
}

void Saver::Save()
{
	std::ofstream out(file);
	json js = __RecursiveCreate(GameObject::FindByName(L"GameWindow"));
	out << js.dump(4);
	out.close(); 
}

void Saver::Load()
{
	std::ifstream in(file);
	json js; in >> js;
	__RecursiveLoad(js);
	in.close();
}

void Saver::SelectFile(std::wstring _file)
{
	file = _file;
}
