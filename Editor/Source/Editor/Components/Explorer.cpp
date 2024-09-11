#include <Editor/Components/Explorer.hpp>
#include <Engine/Components/2D/Transform.hpp>
#include <Engine/Components/2D/Drawers.hpp>
#include <Engine/Components/UI/Scroll.hpp>
#include <Engine/Components/UI/LayoutGroup.hpp>
#include <Engine/Components/UI/Mask.hpp>
#include <Editor/EditorSettings.hpp>
#include <filesystem>

void Explorer::OnCreate()
{
	gameObject->transform->SetSize({ 600,400 });

	top_bar = &GameObject::Create();
	workspace = &GameObject::Create();
	list = &GameObject::Create();

	top_bar->SetParent(gameObject);
	top_bar->AddComponent<Image>()->SetColor(RGBA::Amber);
	workspace->SetParent(gameObject);
	workspace->AddComponent<Image>()->SetColor(RGBA::Azure);
	workspace->AddComponent<Mask>();
	list->SetParent(workspace);

	top_bar->transform->SetSize({ 600, 50 });
	top_bar->transform->SetLocalPosition({ 0,0 }, Transform::Point::LU, Transform::Point::LU);
	top_bar->transform->SetAnchor(0, 0, 1, 0);

	workspace->transform->SetSize({ 600, 350 });
	workspace->transform->SetLocalPosition({ 0,0 }, Transform::Point::LD, Transform::Point::LD);
	workspace->transform->SetAnchor(0, 0, 1, 1);

	list->transform->SetSize({ 600, 500 });
	list->transform->SetLocalPosition({ 0,0 }, Transform::Point::LU, Transform::Point::LU);
	list->transform->SetAnchor(0, 0, 1, 0);

	auto scroll = list->AddComponent<Scroll>();
	auto scr_img = list->AddComponent<Image>();
	auto cglg = list->AddComponent<ColumnGridLayoutGroup>();
	cglg->SetCellSettings(ColumnGridLayoutGroup::ACFS, ColumnGridLayoutGroup::ACFS);
	cglg->SetAlignment(Transform::Point::CC);
	cglg->SetAdaptiveHeight(true);
	//cglg->SetColumnCount(6);
	//cglg->SetCellSize({ 150,150 });
	//cglg->SetControlChildrens(true);
	//cglg->SetCellShift({ 10, 10 });

	scr_img->SetVertexColor(0, RGBA::Amber);
	scr_img->SetVertexColor(1, RGBA::Azure);
	scr_img->SetVertexColor(2, RGBA::Blue);
	scr_img->SetVertexColor(3, RGBA::Cyan);


	for (size_t i = 0; i < 10; i++)
	{
		auto& go = GameObject::Create();
		go.AddComponent<Image>()->SetColor(RGBA::Black);
		go.transform->SetSize({ 100,100 });

		go.SetParent(list);
	}

}
