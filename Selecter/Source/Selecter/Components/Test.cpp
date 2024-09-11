#include <Selecter/Components/Test.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/UI/LayoutGroup.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Scroll.hpp>
#include <Engine/Components/UI/Button.hpp>
#include <Engine/Components/UI/Text.hpp>
#include <Editor/EditorSettings.hpp>
#include <Windows.h>
#include <ShlObj.h>
#include <fstream>

std::filesystem::path SelectFolder() {
	CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

	IFileDialog* pfd; // Указатель на интерфейс IFileDialog

	std::wstring path;

	// Создаем экземпляр IFileDialog
	HRESULT hr = CoCreateInstance(CLSID_FileOpenDialog, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pfd));
	if (SUCCEEDED(hr)) {
		// Устанавливаем опцию для выбора папок
		DWORD dwOptions;
		pfd->GetOptions(&dwOptions);
		pfd->SetOptions(dwOptions | FOS_PICKFOLDERS);

		// Открываем диалоговое окно выбора папки
		hr = pfd->Show(NULL);
		if (SUCCEEDED(hr)) {
			// Получаем выбранную папку
			IShellItem* psiResult;
			hr = pfd->GetResult(&psiResult);
			if (SUCCEEDED(hr)) {
				LPWSTR pszFolderPath;
				hr = psiResult->GetDisplayName(SIGDN_FILESYSPATH, &pszFolderPath);
				if (SUCCEEDED(hr)) {
					path = pszFolderPath;
					CoTaskMemFree(pszFolderPath);
				}
				psiResult->Release();
			}
		}
		pfd->Release();
	}

	CoUninitialize();
	return path;
}

void CreateItem(GameObject& parent, std::wstring text) {
	auto& btn_main = GameObject::Create();
	btn_main.SetParent(parent);

	auto btn = btn_main.AddComponent<Button>();
	auto img = btn_main.AddComponent<Image>();
	auto txt = btn_main.AddComponent<Text>();

	btn_main.transform->SetAnchor(0, 0, 1, 0);
	btn_main.transform->SetSize({ parent.transform->GetWidth(), 50});
	img->SetColor(RGBA::Amber);
	btn->SetNormalColor(RGBA::Amber);

	txt->SetMarginLeft(10);
	txt->SetAlignment(Text::AlignmentHorizontal::Left);
	txt->SetCharacterSize(28);
	txt->SetTextFillColor(RGBA::Black);
	txt->SetText(text);

	btn->SetCallbackOnPress([&](Button* b, MouseButton)
		{
			std::wstring com = std::format(L"Editor \"{}\"", b->gameObject->GetComponent<Text>()->GetText());
			std::wofstream out("command.bat");
			out << com;
			out.close();
			system("command.bat");
		}
	);
}

void Selecter::OnCreate()
{
	gameObject->transform->SetSize({ 800,800 });
	gameObject->transform->SetAnchor(0, 0, 1, 1);

	auto& list = GameObject::Create();
	list.SetParent(gameObject);
	list.AddComponent<Image>()->SetColor(RGBA::Black);

	auto scroll = list.AddComponent<Scroll>();
	list.transform->SetWidth(800);
	list.transform->SetLocalPosition({ 0,0 }, Transform::Point::LU, Transform::Point::LU);
	list.transform->SetAnchor(0, 0, 1, 0);

	auto cglg = list.AddComponent<ColumnGridLayoutGroup>();
	cglg->SetCellSettings(ColumnGridLayoutGroup::ACFS, ColumnGridLayoutGroup::FCAS);
	cglg->SetAlignment(Transform::Point::LC);
	cglg->SetColumnCount(1);
	cglg->SetHeightShift(5);
	cglg->SetTotalAlignment(Transform::Point::CC);
	cglg->SetAdaptiveHeight(true);

	for (auto u : EditorSettings::AllProjects()) {
		CreateItem(list, u);
	}


	///// Create /////
	{
		auto& btn_create = GameObject::Create();
		btn_create.SetParent(gameObject);

		auto btn = btn_create.AddComponent<Button>();
		auto img = btn_create.AddComponent<Image>();
		auto txt = btn_create.AddComponent<Text>();

		btn_create.transform->SetAnchor(0, 1, 0, 1);
		btn_create.transform->SetSize({ 150,60 });
		btn_create.transform->SetLocalPosition({ 0,0 }, Transform::Point::LD, Transform::Point::LD);
		img->SetColor(RGBA::PoisonGreen);
		btn->SetNormalColor(RGBA::PoisonGreen);

		txt->SetCharacterSize(28);
		txt->SetTextFillColor(RGBA::Black);
		txt->SetText(L"Создать");

	}
	
	///// Select /////
	{
		auto& btn_select = GameObject::Create();
		btn_select.SetParent(gameObject);

		auto btn = btn_select.AddComponent<Button>();
		auto img = btn_select.AddComponent<Image>();
		auto txt = btn_select.AddComponent<Text>();

		btn_select.transform->SetAnchor(1, 1, 1, 1);
		btn_select.transform->SetSize({ 150,60 });
		btn_select.transform->SetLocalPosition({ 0,0 }, Transform::Point::RD, Transform::Point::RD);
		img->SetColor(RGBA::PoisonGreen);
		btn->SetNormalColor(RGBA::PoisonGreen);

		txt->SetCharacterSize(28);
		txt->SetTextFillColor(RGBA::Black);
		txt->SetText(L"Выбрать");
		
		btn->SetCallbackOnPress([&](Button*, MouseButton)
			{
				auto path = SelectFolder();
				if (path.empty()) return;

				for (auto u : list.GetChildrens()) {
					auto an_path = u->GetComponent<Text>()->GetText();
					if (an_path == path) return;
				}

				EditorSettings::AddProject(path);
				EditorSettings::Update();

				CreateItem(list, path);
			}
		);
	}
}

void Selecter::Update()
{
}
