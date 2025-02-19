#include "ViewportGUI.hpp"
#include <Engine/Serialization/Object.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/Window/Windower.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>


void ViewportGUI::Awake()
{
}

std::shared_ptr<GameObject> ABCDE(std::shared_ptr<GameObject> obj, std::vector<std::shared_ptr<GameObject>> const& objects) {
	if (!obj) {
		return objects.back();
	}
	if (objects.size() == 1) return objects.front();
	for(auto it = objects.rbegin(); it != objects.rend(); it++)
	{
		if (*it == obj) {
			auto it_next = it;
			it_next++;
			if (it_next != objects.rend()) return *it_next;
		}
	}
	return objects.back();
}

void ViewportGUI::OnGUI()
{
	ImGui::Begin("GameWindow");
	{
		auto& viewport = Windower::GetViewPort();
		auto tex = (ImTextureID)viewport.getTexture().getNativeHandle();
		ImGui::BeginChild("GameRender");

		ImVec2 wsize = ImGui::GetWindowSize();
		auto sceneSize = Windower::GetViewPort().getSize();
		ImVec2 imageStartPos = ImGui::GetCursorScreenPos();
		ImGui::Image(tex, wsize, ImVec2(0, 1), ImVec2(1, 0));

		if (sceneSize.x != wsize.x || sceneSize.y != wsize.y) {
			if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
				Windower::GetViewPort().create(wsize.x, wsize.y);
		}
		auto p = ImGui::GetWindowPos();
		viewport.pos = { p.x, p.y };

		ImGui::SetCursorScreenPos(imageStartPos);
		static int i{ 0 };
		ImGui::RadioButton("Move##GameWindow", &i, 0);
		ImGui::RadioButton("Size##GameWindow", &i, 1);
		ImGui::RadioButton("Rotate##GameWindow", &i, 2);

		ImGui::EndChild();

		if (!OverViewPortGUI::physicsActive && !OverViewPortGUI::pause) {
			bool isItemClicked = ImGui::IsItemClicked(ImGuiMouseButton_Left);

			if (!Hierarchy::selectedObject.expired()) {
				std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();

				Vector2 topLeft = object->transform->GetGlobalPosition(Transform::Point::LU);
				Vector2 bottomRight = object->transform->GetGlobalPosition(Transform::Point::RD);

				topLeft = Camera::GetActiveCamera()->WorldToScreen(topLeft);
				bottomRight = Camera::GetActiveCamera()->WorldToScreen(bottomRight);

				topLeft += viewport.pos;
				bottomRight += viewport.pos;

				//ImGui::GetForegroundDrawList()->AddCircleFilled({ topLeft.x, topLeft.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
				//ImGui::GetForegroundDrawList()->AddCircleFilled({ topLeft.x, bottomRight.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
				//ImGui::GetForegroundDrawList()->AddCircleFilled({ bottomRight.x, bottomRight.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
				//ImGui::GetForegroundDrawList()->AddCircleFilled({ bottomRight.x, topLeft.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
				ImGui::GetForegroundDrawList()->AddLine({ topLeft.x, topLeft.y }, { topLeft.x, bottomRight.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
				ImGui::GetForegroundDrawList()->AddLine({ topLeft.x, bottomRight.y }, { bottomRight.x, bottomRight.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
				ImGui::GetForegroundDrawList()->AddLine({ bottomRight.x, bottomRight.y }, { bottomRight.x, topLeft.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
				ImGui::GetForegroundDrawList()->AddLine({ bottomRight.x, topLeft.y }, { topLeft.x, topLeft.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);

			}

			if (!Hierarchy::selectedObject.expired()) {
				if (i == 0) {
					std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();

					Vector2 center = object->transform->GetGlobalPosition(Transform::Point::CC);
					center = Camera::GetActiveCamera()->WorldToScreen(center);
					center += viewport.pos;

					ImDrawList* drawList = ImGui::GetForegroundDrawList();
					ImVec2 startX = { center.x, center.y };
					ImVec2 endX = { center.x + 50, center.y };
					ImVec2 startY = { center.x, center.y };
					ImVec2 endY = { center.x, center.y + 50 };

					// Определяем области для обработки клика
					ImRect rectX({ center.x, center.y - 5 }, { center.x + 55, center.y + 5 });
					ImRect rectY({ center.x - 5, center.y }, { center.x + 5, center.y + 55 });
					ImRect rectXY({ center.x - 10, center.y - 10 }, { center.x + 10, center.y + 10 });

					static bool draggingX = false;
					static bool draggingY = false;
					static bool draggingXY = false;
					static Vector2 grabDelta;

					// Проверка нажатия на ось XY
					if (ImGui::IsMouseHoveringRect(rectXY.Min, rectXY.Max) && ImGui::IsMouseClicked(0)) {
						draggingXY = true;
						isItemClicked = false;
						grabDelta = Vector2(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y) - center;
					}
					// Проверка нажатия на ось X
					else if (ImGui::IsMouseHoveringRect(rectX.Min, rectX.Max) && ImGui::IsMouseClicked(0)) {
						draggingX = true;
						isItemClicked = false;
						grabDelta = Vector2(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y) - center;
						grabDelta.y = 0;
					}
					// Проверка нажатия на ось Y
					else if (ImGui::IsMouseHoveringRect(rectY.Min, rectY.Max) && ImGui::IsMouseClicked(0)) {
						draggingY = true;
						isItemClicked = false;
						grabDelta = Vector2(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y) - center;
						grabDelta.x = 0;
					}


					// Обрабатываем перетаскивание
					if (draggingXY && ImGui::IsMouseDragging(0)) {
						Vector2 delta(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y);
						object->transform->SetGlobalPosition(Camera::GetActiveCamera()->ScreenToWorld(-grabDelta + delta));
					}
					else if (draggingX && ImGui::IsMouseDragging(0)) {
						object->transform->SetGlobalX(Camera::GetActiveCamera()->ScreenToWorld(-grabDelta + Vector2( ImGui::GetIO().MousePos.x , 0)).x);
					}
					else if (draggingY && ImGui::IsMouseDragging(0)) {
						object->transform->SetGlobalY(Camera::GetActiveCamera()->ScreenToWorld(-grabDelta + Vector2( 0, ImGui::GetIO().MousePos.y)).y);
					}

					// Сбрасываем флаги, если мышь отпущена
					if (ImGui::IsMouseReleased(0)) {
						draggingX = false;
						draggingY = false;
						draggingXY = false;
					}

					// Рисуем стрелки
					drawList->AddLine(startX, endX, ImGui::GetColorU32({ 1,0,0,1 }), 4);
					drawList->AddTriangleFilled({ endX.x - 5, endX.y + 5 }, { endX.x + 5, endX.y }, { endX.x - 5, endX.y - 5 }, ImGui::GetColorU32({ 1,0,0,1 }));

					drawList->AddLine(startY, endY, ImGui::GetColorU32({ 1,0,0,1 }), 4);
					drawList->AddTriangleFilled({ endY.x + 5 , endY.y - 5 }, { endY.x, endY.y + 5 }, { endY.x - 5 , endY.y - 5 }, ImGui::GetColorU32({ 1,0,0,1 }));

					drawList->AddCircleFilled({ center.x, center.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
				}
				else if (i == 1) {

				}
				else if (i == 2) {

				}
			}

			if (isItemClicked) {
				auto objects = MouseModule::CastPointer();
				if (!objects.empty()) {
					Hierarchy::selectedObject = ABCDE(Hierarchy::selectedObject.lock(), objects);
				}
				else {
					Hierarchy::selectedObject.reset();
				}
			}
		}
	}
	ImGui::End();
}

void ViewportGUI::OnDestroy()
{
}
