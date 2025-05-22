#include <ImGUI/ImGUI.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Engine/Serialization/Object.hpp>
#include <Editor/Components/ViewportGUI.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>
#include <Engine/Graphics/RenderSource.hpp>


void ViewportGUI::Awake()
{
	ind = allOpenedViewports.size();
	allOpenedViewports.push_front(this);
	it = allOpenedViewports.begin();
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
	ImGui::Begin(std::format("GameWindow##{}", ind).c_str(), nullptr, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

	// Получаем размер содержимого окна
	auto _win_size = ImGui::GetContentRegionAvail();;
	Vector2i window_size{ (int)_win_size.x, (int)_win_size.y };

	if (renderTarget)
	{
		std::shared_ptr<RenderTexture> ptr = std::dynamic_pointer_cast<RenderTexture>(renderTarget);

		if (ptr) {

			Vector2i target_size = renderTarget->GetSize();
			if (target_size.x != window_size.x || target_size.y != window_size.y) {
				ptr->Resize({ window_size.x, window_size.y });
				ptr->SaveFileObject();
			}

			// Рисуем текстуру в всё доступное пространство
			ImGui::Image(renderTarget->GetHandle(), _win_size, ImVec2(0, 1), ImVec2(1, 0));

			ImVec2 image_screen_pos = ImGui::GetItemRectMin();
			imagePos.x = image_screen_pos.x;
			imagePos.y = image_screen_pos.y;

		}
	}

	ImGui::End();

	//ImGui::Begin("GameWindow");
	//{
	//	auto& viewport = Windower::GetViewPort();
	//	auto tex = (ImTextureID)viewport.getTexture().getNativeHandle();
	//	ImGui::BeginChild("GameRender");
	//
	//	ImVec2 wsize = ImGui::GetWindowSize();
	//	auto sceneSize = Windower::GetViewPort().getSize();
	//	ImVec2 imageStartPos = ImGui::GetCursorScreenPos();
	//	ImGui::Image(tex, wsize, ImVec2(0, 1), ImVec2(1, 0));
	//	
	//
	//	if (sceneSize.x != wsize.x || sceneSize.y != wsize.y) {
	//		if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
	//			Windower::GetViewPort().create(wsize.x, wsize.y);
	//	}
	//	auto p = ImGui::GetWindowPos();
	//	viewport.pos = { p.x, p.y };
	//
	//	ImGui::SetCursorScreenPos(imageStartPos);
	//	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 10.0f)); // Увеличиваем отступы
	//	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 5.0f); // Закругляем углы
	//	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10.0f, 10.0f)); // Отступы между элементами
	//
	//	static int i = 0;
	//	ImGui::RadioButton("Move##GameWindow", &i, 0);
	//	ImGui::RadioButton("Frame##GameWindow", &i, 1);
	//	ImGui::RadioButton("Rotate##GameWindow", &i, 2);
	//
	//	ImGui::PopStyleVar(3); // Возвращаем значения стилей обратно
	//
	//	ImGui::EndChild();
	//
	//	if (!OverViewPortGUI::physicsActive && !OverViewPortGUI::pause) {
	//		bool isItemClicked = ImGui::IsItemClicked(ImGuiMouseButton_Left);
	//
	//		if (!Hierarchy::selectedObject.expired()) {
	//			std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();
	//
	//			Vector2 topLeft = object->transform->GetGlobalPosition(Transform::Point::LU);
	//			Vector2 bottomRight = object->transform->GetGlobalPosition(Transform::Point::RD);
	//
	//			topLeft = Camera::GetActiveCamera()->WorldToScreen(topLeft);
	//			bottomRight = Camera::GetActiveCamera()->WorldToScreen(bottomRight);
	//
	//			topLeft += viewport.pos;
	//			bottomRight += viewport.pos;
	//
	//			//ImGui::GetForegroundDrawList()->AddCircleFilled({ topLeft.x, topLeft.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
	//			//ImGui::GetForegroundDrawList()->AddCircleFilled({ topLeft.x, bottomRight.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
	//			//ImGui::GetForegroundDrawList()->AddCircleFilled({ bottomRight.x, bottomRight.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
	//			//ImGui::GetForegroundDrawList()->AddCircleFilled({ bottomRight.x, topLeft.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
	//			ImGui::GetForegroundDrawList()->AddLine({ topLeft.x, topLeft.y }, { topLeft.x, bottomRight.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
	//			ImGui::GetForegroundDrawList()->AddLine({ topLeft.x, bottomRight.y }, { bottomRight.x, bottomRight.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
	//			ImGui::GetForegroundDrawList()->AddLine({ bottomRight.x, bottomRight.y }, { bottomRight.x, topLeft.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
	//			ImGui::GetForegroundDrawList()->AddLine({ bottomRight.x, topLeft.y }, { topLeft.x, topLeft.y }, ImGui::GetColorU32({ 0,0,0,1 }), 3);
	//
	//		}
	//
	//		if (!Hierarchy::selectedObject.expired()) {
	//			if (i == 0) {
	//				std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();
	//
	//				Vector2 center = object->transform->GetGlobalPosition(Transform::Point::CC);
	//				center = Camera::GetActiveCamera()->WorldToScreen(center);
	//				center += viewport.pos;
	//
	//				ImDrawList* drawList = ImGui::GetForegroundDrawList();
	//				ImVec2 startX = { center.x, center.y };
	//				ImVec2 endX = { center.x + 50, center.y };
	//				ImVec2 startY = { center.x, center.y };
	//				ImVec2 endY = { center.x, center.y + 50 };
	//
	//				// Определяем области для обработки клика
	//				ImRect rectX({ center.x, center.y - 5 }, { center.x + 55, center.y + 5 });
	//				ImRect rectY({ center.x - 5, center.y }, { center.x + 5, center.y + 55 });
	//				ImRect rectXY({ center.x - 10, center.y - 10 }, { center.x + 10, center.y + 10 });
	//
	//				static bool draggingX = false;
	//				static bool draggingY = false;
	//				static bool draggingXY = false;
	//				static Vector2 grabDelta;
	//				
	//				// Проверка нажатия на ось XY
	//				if (ImGui::IsMouseHoveringRect(rectXY.Min, rectXY.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingXY = true;
	//					isItemClicked = false;
	//					grabDelta = Vector2(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y) - center;
	//				}
	//				// Проверка нажатия на ось X
	//				else if (ImGui::IsMouseHoveringRect(rectX.Min, rectX.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingX = true;
	//					isItemClicked = false;
	//					grabDelta = Vector2(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y) - center;
	//					grabDelta.y = 0;
	//				}
	//				// Проверка нажатия на ось Y
	//				else if (ImGui::IsMouseHoveringRect(rectY.Min, rectY.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingY = true;
	//					isItemClicked = false;
	//					grabDelta = Vector2(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y) - center;
	//					grabDelta.x = 0;
	//				}
	//
	//
	//				// Обрабатываем перетаскивание
	//				if (draggingXY && ImGui::IsMouseDragging(0)) {
	//					Vector2 delta(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y);
	//					object->transform->SetGlobalPosition(Camera::GetActiveCamera()->ScreenToWorld(-grabDelta + delta));
	//				}
	//				else if (draggingX && ImGui::IsMouseDragging(0)) {
	//					object->transform->SetGlobalX(Camera::GetActiveCamera()->ScreenToWorld(-grabDelta + Vector2( ImGui::GetIO().MousePos.x , 0)).x);
	//				}
	//				else if (draggingY && ImGui::IsMouseDragging(0)) {
	//					object->transform->SetGlobalY(Camera::GetActiveCamera()->ScreenToWorld(-grabDelta + Vector2( 0, ImGui::GetIO().MousePos.y)).y);
	//				}
	//
	//				// Сбрасываем флаги, если мышь отпущена
	//				if (ImGui::IsMouseReleased(0)) {
	//					draggingX = false;
	//					draggingY = false;
	//					draggingXY = false;
	//				}
	//
	//				// Рисуем стрелки
	//				drawList->AddLine(startX, endX, ImGui::GetColorU32({ 1,0,0,1 }), 4);
	//				drawList->AddTriangleFilled({ endX.x - 5, endX.y + 5 }, { endX.x + 5, endX.y }, { endX.x - 5, endX.y - 5 }, ImGui::GetColorU32({ 1,0,0,1 }));
	//
	//				drawList->AddLine(startY, endY, ImGui::GetColorU32({ 1,0,0,1 }), 4);
	//				drawList->AddTriangleFilled({ endY.x + 5 , endY.y - 5 }, { endY.x, endY.y + 5 }, { endY.x - 5 , endY.y - 5 }, ImGui::GetColorU32({ 1,0,0,1 }));
	//
	//				drawList->AddCircleFilled({ center.x, center.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
	//			}
	//			else if (i == 1) {
	//				std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();
	//
	//				auto activeCamera = Camera::GetActiveCamera();
	//				auto top_left = activeCamera->WorldToScreen(object->transform->GetGlobalPosition(Transform::Point::LU));
	//				auto bottom_right = activeCamera->WorldToScreen(object->transform->GetGlobalPosition(Transform::Point::RD));
	//
	//				top_left += viewport.pos;
	//				bottom_right += viewport.pos;
	//
	//				ImDrawList* drawList = ImGui::GetForegroundDrawList();
	//
	//				// Определяем области для обработки клика
	//				ImRect rectTL({ top_left.x - 10,top_left.y - 10 }, { top_left.x + 10,top_left.y + 10 });
	//				ImRect rectTR({ bottom_right.x - 5,top_left.y - 5 }, { bottom_right.x + 5,top_left.y + 5 });
	//				ImRect rectBL({ top_left.x - 5,bottom_right.y - 5 }, { top_left.x + 5,bottom_right.y + 5 });
	//				ImRect rectBR({ bottom_right.x - 5,bottom_right.y - 5 }, { bottom_right.x + 5,bottom_right.y + 5 });
	//
	//				ImRect rectT({ (top_left.x + bottom_right.x) / 2 - 10, top_left.y - 10 }, { (top_left.x + bottom_right.x) / 2 + 10,top_left.y + 10 });
	//				ImRect rectB({ (top_left.x + bottom_right.x) / 2 - 10, bottom_right.y - 10 }, { (top_left.x + bottom_right.x) / 2 + 10,bottom_right.y + 10 });
	//				ImRect rectL({ top_left.x - 10, (top_left.y + bottom_right.y) / 2 - 10 }, { top_left.x + 10, (top_left.y + bottom_right.y) / 2 + 10 });
	//				ImRect rectR({ bottom_right.x - 10, (top_left.y + bottom_right.y) / 2 - 10 }, { bottom_right.x + 10, (top_left.y + bottom_right.y) / 2 + 10 });
	//
	//				static bool draggingTL = false;
	//				static bool draggingTR = false;
	//				static bool draggingBL = false;
	//				static bool draggingBR = false;
	//
	//				static bool draggingL = false;
	//				static bool draggingT = false;
	//				static bool draggingR = false;
	//				static bool draggingB = false;
	//				
	//				static Vector2 grabDelta;
	//
	//				if (ImGui::IsMouseHoveringRect(rectTL.Min, rectTL.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingTL = true;
	//					isItemClicked = false;
	//				}
	//				else if (ImGui::IsMouseHoveringRect(rectTR.Min, rectTR.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingTR = true;
	//					isItemClicked = false;
	//				}
	//				else if (ImGui::IsMouseHoveringRect(rectBL.Min, rectBL.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingBL = true;
	//					isItemClicked = false;
	//				}
	//				else if (ImGui::IsMouseHoveringRect(rectBR.Min, rectBR.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingBR = true;
	//					isItemClicked = false;
	//				}
	//				else if (ImGui::IsMouseHoveringRect(rectT.Min, rectT.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingT = true;
	//					isItemClicked = false;
	//				}
	//				else if (ImGui::IsMouseHoveringRect(rectL.Min, rectL.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingL = true;
	//					isItemClicked = false;
	//				}
	//				else if (ImGui::IsMouseHoveringRect(rectR.Min, rectR.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingR = true;
	//					isItemClicked = false;
	//				}
	//				else if (ImGui::IsMouseHoveringRect(rectB.Min, rectB.Max) && ImGui::IsMouseClicked(0)) {
	//					draggingB = true;
	//					isItemClicked = false;
	//				}
	//
	//				auto io = ImGui::GetIO();
	//
	//				// Обрабатываем перетаскивание
	//				if (draggingTL) {
	//					object->transform->SetGlobalBorderPosition(Camera::GetActiveCamera()->ScreenToWorld({io.MousePos.x, io.MousePos.y}), Transform::Point::LU);
	//				}
	//				else if (draggingTR) {
	//					object->transform->SetGlobalBorderPosition(Camera::GetActiveCamera()->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::RU);
	//				}
	//				else if (draggingBR) {
	//					object->transform->SetGlobalBorderPosition(Camera::GetActiveCamera()->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::RD);
	//				}
	//				else if (draggingBL) {
	//					object->transform->SetGlobalBorderPosition(Camera::GetActiveCamera()->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::LD);
	//				}
	//
	//				else if (draggingT) {
	//					object->transform->SetGlobalBorderPosition(Camera::GetActiveCamera()->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::CU);
	//				}
	//				else if (draggingL) {
	//					object->transform->SetGlobalBorderPosition(Camera::GetActiveCamera()->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::LC);
	//				}
	//				else if (draggingR) {
	//					object->transform->SetGlobalBorderPosition(Camera::GetActiveCamera()->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::RC);
	//				}
	//				else if (draggingB) {
	//					object->transform->SetGlobalBorderPosition(Camera::GetActiveCamera()->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::CD);
	//				}
	//
	//				// Сбрасываем флаги, если мышь отпущена
	//				if (ImGui::IsMouseReleased(0)) {
	//					draggingTL = false;
	//					draggingTR = false;
	//					draggingBL = false;
	//					draggingBR = false;
	//					draggingT = false;
	//					draggingL = false;
	//					draggingR = false;
	//					draggingB = false;
	//				}
	//
	//				// Рисуем круги
	//				drawList->AddCircleFilled({ top_left.x, top_left.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
	//				drawList->AddCircleFilled({ top_left.x, bottom_right.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
	//				drawList->AddCircleFilled({ bottom_right.x, top_left.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
	//				drawList->AddCircleFilled({ bottom_right.x, bottom_right.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
	//
	//				drawList->AddCircleFilled(rectT.GetCenter(), 5, ImGui::GetColorU32({0.9f,0.1f,0,1}));
	//				drawList->AddCircleFilled(rectL.GetCenter(), 5, ImGui::GetColorU32({0.9f,0.1f,0,1}));
	//				drawList->AddCircleFilled(rectR.GetCenter(), 5, ImGui::GetColorU32({0.9f,0.1f,0,1}));
	//				drawList->AddCircleFilled(rectB.GetCenter(), 5, ImGui::GetColorU32({0.9f,0.1f,0,1}));
	//			}
	//			else if (i == 2) {
	//
	//			}
	//		}
	//
	//		if (isItemClicked) {
	//			auto objects = MouseModule::CastPointer();
	//			if (!objects.empty()) {
	//				Hierarchy::selectedObject = ABCDE(Hierarchy::selectedObject.lock(), objects);
	//			}
	//			else {
	//				Hierarchy::selectedObject.reset();
	//			}
	//		}
	//	}
	//}
	//ImGui::End();
}

void ViewportGUI::OnDestroy()
{
	allOpenedViewports.erase(it);
}


bool ViewportGUI::ContainsPoint(Vector2 point) const 
{
	if (!renderTarget) return false;
	point -= imagePos;
	return point.AllMoreEqThan(0) && point.AllLessEqThan(renderTarget->GetSize());
}

Vector2 ViewportGUI::GetPosition() const 
{
	return imagePos;
}

Vector2 ViewportGUI::GetSize() const
{
	return renderTarget ? renderTarget->GetSize() : 0;
}