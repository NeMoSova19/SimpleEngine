#include <Editor/Components/EditorCamera.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Graphics/Material.hpp>
#include <Engine/Core/Draft.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Engine/Window/Time.hpp>



#include <Editor/Components/CommandHistory.hpp>

class MoveObject2DCommand : public ICommand {
public:
	MoveObject2DCommand(std::string uuid, const Vector2& from, const Vector2& to)
		: uuid(uuid), m_oldPosition(from), m_newPosition(to) {
	}

	void Execute() override {
		if (UUIDObject::HasObjectByUUID(uuid)) {
			UUIDObject::GetObjectByUUID<GameObject>(uuid)->transform->SetPosition(m_newPosition);

		}
	}

	void Unexecute() override {
		if (UUIDObject::HasObjectByUUID(uuid)) {
			UUIDObject::GetObjectByUUID<GameObject>(uuid)->transform->SetPosition(m_oldPosition);
		}
	}

private:
	std::string uuid;
	Vector2 m_oldPosition;
	Vector2 m_newPosition;
};

class MoveObject3DCommand : public ICommand {
public:
	MoveObject3DCommand(std::string uuid, const Vector3& from, const Vector3& to)
		: uuid(uuid), m_oldPosition(from), m_newPosition(to) {
	}

	void Execute() override {
		if (UUIDObject::HasObjectByUUID(uuid)) {
			UUIDObject::GetObjectByUUID<GameObject>(uuid)->transform->SetPosition(m_newPosition);

		}
	}

	void Unexecute() override {
		if (UUIDObject::HasObjectByUUID(uuid)) {
			UUIDObject::GetObjectByUUID<GameObject>(uuid)->transform->SetPosition(m_oldPosition);
		}
	}

private:
	std::string uuid;
	Vector3 m_oldPosition;
	Vector3 m_newPosition;
};

class EditFrameObjectCommand : public ICommand {
public:
	EditFrameObjectCommand(std::string uuid, const Vector2& fromPos, const Vector2& toPos, const Vector2& fromSize, const Vector2& toSize)
		: uuid(uuid), m_oldPosition(fromPos), m_newPosition(toPos), m_oldSize(fromSize), m_newSize(toSize) {
	}

	void Execute() override {
		if (UUIDObject::HasObjectByUUID(uuid)) {
			UUIDObject::GetObjectByUUID<GameObject>(uuid)->transform->SetPosition(m_newPosition);
			UUIDObject::GetObjectByUUID<GameObject>(uuid)->transform->SetSize(m_newSize);
		}
	}

	void Unexecute() override {
		if (UUIDObject::HasObjectByUUID(uuid)) {
			UUIDObject::GetObjectByUUID<GameObject>(uuid)->transform->SetPosition(m_oldPosition);
			UUIDObject::GetObjectByUUID<GameObject>(uuid)->transform->SetSize(m_oldSize);
		}
	}

private:
	std::string uuid;
	Vector2 m_oldPosition;
	Vector2 m_newPosition;
	Vector2 m_oldSize;
	Vector2 m_newSize;
};


std::list<std::weak_ptr<GameObject>> CastPointer(Vector2 mouseMappedPosition) {
	std::list<std::weak_ptr<GameObject>> findObjects;

	EventController::CallAllGameObjects(
		[&](std::shared_ptr<GameObject> e) { // выполняется первым

			if (e->transform->Contains(mouseMappedPosition))
			{
				if (!e->HasComponent<Camera>() && !e->HasComponent<EditorCamera>()) {
					findObjects.emplace_front(e);
				}
			}

		},
		[&](std::shared_ptr<GameObject> e) {}
	);

	return findObjects;
}

Vector3 RayIntersectsPlane(const Vector3& rayOrigin, const Vector3& rayDir, const Vector3& planeNormal, const Vector3& planePoint)
{
	// Скалярное произведение направления луча и нормали плоскости
	float denom = planeNormal.DotProduct(rayDir);

	// Луч параллелен плоскости?
	if (fabs(denom) < 1e-6f)
	{
		return 0;
	}

	// Вектор от начала луча к точке на плоскости
	Vector3 diff = planePoint - rayOrigin;

	// Параметр t вдоль луча
	float t = planeNormal.DotProduct(diff) / denom;

	// Если пересечение находится "за спиной" (по лучу в отрицательном направлении)
	if (t < 0.0f)
	{
		return 0;
	}

	// Точка пересечения
	return rayOrigin + rayDir * t;
}

bool RayIntersectsAABB(const Vector3& rayOrigin, const Vector3& rayDir,
	const Cube& cube, float& tNear) // выход: расстояние до пересечения
{
	auto minAABB = cube.LeftTopBack();
	auto maxAABB = cube.RightBottomFront();

	float tmin = (minAABB.x - rayOrigin.x) / rayDir.x;
	float tmax = (maxAABB.x - rayOrigin.x) / rayDir.x;
	if (tmin > tmax) std::swap(tmin, tmax);

	float tymin = (minAABB.y - rayOrigin.y) / rayDir.y;
	float tymax = (maxAABB.y - rayOrigin.y) / rayDir.y;
	if (tymin > tymax) std::swap(tymin, tymax);

	if ((tmin > tymax) || (tymin > tmax))
		return false;

	if (tymin > tmin) tmin = tymin;
	if (tymax < tmax) tmax = tymax;

	float tzmin = (minAABB.z - rayOrigin.z) / rayDir.z;
	float tzmax = (maxAABB.z - rayOrigin.z) / rayDir.z;
	if (tzmin > tzmax) std::swap(tzmin, tzmax);

	if ((tmin > tzmax) || (tzmin > tmax))
		return false;

	if (tzmin > tmin) tmin = tzmin;
	if (tzmax < tmax) tmax = tzmax;

	tNear = tmin;
	return true;
}

std::list<std::weak_ptr<GameObject>> CastPointer3D(const Vector3& rayOrigin, const Vector3& rayDir) {
	std::list<std::weak_ptr<GameObject>> findObjects;

	EventController::CallAllGameObjects(
		[&](std::shared_ptr<GameObject> e) { // выполняется первым
			auto& transform = e->transform; float dist;
			if (RayIntersectsAABB(rayOrigin, rayDir, transform->GetCube(), dist))
			{
				if (!e->HasComponent<Camera>() && !e->HasComponent<EditorCamera>()) {
					findObjects.emplace_front(e);
				}
			}

		},
		[&](std::shared_ptr<GameObject> e) {}
	);

	return findObjects;
}

extern std::weak_ptr<GameObject> ABCDE(std::weak_ptr<GameObject> obj, std::list<std::weak_ptr<GameObject>> const& objects);

static int editorCamera_i{ 0 };
static int editorCamera_j{ 2 };

void EditorCamera::OnGUI() 
{
	if (is_active_window = ImGui::Begin("EditorCamera", nullptr, ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse))
	{
		if (!renderTarget) { ImGui::End(); return; }
		std::shared_ptr<RenderTexture>& ptr = renderTarget;

		// Получаем размер содержимого окна
		ImVec2 winSize_im = ImGui::GetContentRegionAvail();;
		Vector2i winSize{ (int)winSize_im.x, (int)winSize_im.y };


		// Получаем точку начала текстуры
		ImVec2 topLeft_im = ImGui::GetCursorScreenPos();
		Vector2 topLeft{ topLeft_im.x, topLeft_im.y };
		imagePos = topLeft;
		imageSize = winSize;

		// Изменение размера текстуры
		Vector2i target_size = renderTarget->GetSize();
		if (target_size.x != winSize.x || target_size.y != winSize.y) {
			ptr->Resize({ winSize.x, winSize.y });
		}

		// Рисуем текстуру во всё доступное пространство
		ImGui::Image(renderTarget->GetHandle(), winSize_im, ImVec2(0, 1), ImVec2(1, 0));
		bool isItemClicked = ImGui::IsItemClicked(ImGuiMouseButton_Left);



		//if (!OverViewPortGUI::physicsActive && !OverViewPortGUI::pause || !OverViewPortGUI::physicsActive && OverViewPortGUI::pause)
		{
			// Кнопочки
			ImGui::SetCursorScreenPos(topLeft_im);
			//ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10.0f, 10.0f)); // Увеличиваем отступы
			//ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 5.0f); // Закругляем углы
			//ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(10.0f, 10.0f)); // Отступы между элементами

			{
				// Рисуем прямоугольник позади контента
				ImU32 bgColor = IM_COL32(0, 0, 0, 128); // Полупрозрачный черный
				float rounding = 4.0f; // Скругление углов
				static ImVec2 endPos{ 0, 0 };

				ImGui::GetWindowDrawList()->AddRectFilled(topLeft_im, endPos, bgColor, rounding);

				// Начинаем группу для автоматического расчета размеров
				ImGui::BeginGroup();

				// === Контент ===
				ImGui::TextUnformatted("Cam speed: ");
				ImGui::SameLine();
				if (ImGui::RadioButton("10##speed", &editorCamera_j, 0)) speed = 10.f;
				ImGui::SameLine();
				if (ImGui::RadioButton("50##speed", &editorCamera_j, 1)) speed = 50.f;
				ImGui::SameLine();
				if (ImGui::RadioButton("100##speed", &editorCamera_j, 2)) speed = 100.f;
				ImGui::SameLine();
				if (ImGui::RadioButton("200##speed", &editorCamera_j, 3)) speed = 200.f;
				ImGui::SameLine();
				if (ImGui::RadioButton("300##speed", &editorCamera_j, 4)) speed = 300.f;
				// === Конец контента ===

				ImGui::EndGroup();

				// Получаем правый нижний угол области после отрисовки контента
				endPos = ImGui::GetItemRectMax();

				static bool rect1{ false };
				if (ImGui::IsMouseHoveringRect(topLeft_im, endPos)) {
					MouseModule::Lock();
					rect1 = true;
				}
				else if (rect1) {
					MouseModule::Unlock();
					rect1 = false;
				}
			}

			{
				// Рисуем прямоугольник позади контента
				ImU32 bgColor = IM_COL32(0, 0, 0, 128); // Полупрозрачный черный
				float rounding = 4.0f; // Скругление углов
				ImVec2 startPos = ImGui::GetCursorScreenPos();
				static ImVec2 endPos{ 0, 0 };

				ImGui::GetWindowDrawList()->AddRectFilled(startPos, endPos, bgColor, rounding);

				// Начинаем группу для автоматического расчета размеров
				ImGui::BeginGroup();

				// === Контент ===
				ImGui::RadioButton("Move##GameWindow", &editorCamera_i, 0);
				ImGui::RadioButton("Frame##GameWindow", &editorCamera_i, 1);
				ImGui::RadioButton("Rotate##GameWindow", &editorCamera_i, 2);
				// === Конец контента ===

				ImGui::EndGroup();

				// Получаем правый нижний угол области после отрисовки контента
				endPos = ImGui::GetItemRectMax();

				static bool rect2{ false };
				if (ImGui::IsMouseHoveringRect(startPos, endPos)) {
					MouseModule::Lock();
					rect2 = true;
				}
				else if (rect2) {
					MouseModule::Unlock();
					rect2 = false;
				}
			}

			//ImGui::PopStyleVar(3); // Возвращаем значения стилей обратно

			static Vector2 startPos; ///////////
			static Vector2 startSize; ///////////

			if (!Hierarchy::selectedObject.expired()) {
				std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();
				Vector2 center = object->transform->GetGlobalPosition();
				std::shared_ptr<EditorCamera> camera = this->GetSharedPtr<EditorCamera>();
				if (!camera) {
					Logger::LogErrLST("Camera not found");
					ImGui::End();
					return;
				}
				center = camera->WorldToScreen(center);
				ImDrawList* drawList = ImGui::GetForegroundDrawList();

				auto& transform = object->transform;
				auto posByPivot = transform->GetPosition(ITransform::Type::Global);
				auto size_2 = transform->GetSize() / 2.f;

				if (viewIs2d)
				{
					Vector2 obj_tl = posByPivot - size_2;
					Vector2 obj_br = posByPivot + size_2;

					obj_tl = camera->WorldToScreen(obj_tl);
					obj_br = camera->WorldToScreen(obj_br);

					//ImGui::GetForegroundDrawList()->AddCircleFilled({ topLeft.x, topLeft.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
					//ImGui::GetForegroundDrawList()->AddCircleFilled({ topLeft.x, bottomRight.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
					//ImGui::GetForegroundDrawList()->AddCircleFilled({ bottomRight.x, bottomRight.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
					//ImGui::GetForegroundDrawList()->AddCircleFilled({ bottomRight.x, topLeft.y }, 6, ImGui::GetColorU32({ 1,0,0,1 }), 0);
					ImGui::GetForegroundDrawList()->AddLine({ obj_tl.x, obj_tl.y }, { obj_tl.x, obj_br.y }, ImGui::GetColorU32({ 0.2f,0.2f,0.2f,0.6f }), 2);
					ImGui::GetForegroundDrawList()->AddLine({ obj_tl.x, obj_br.y }, { obj_br.x, obj_br.y }, ImGui::GetColorU32({ 0.2f,0.2f,0.2f,0.6f }), 2);
					ImGui::GetForegroundDrawList()->AddLine({ obj_br.x, obj_br.y }, { obj_br.x, obj_tl.y }, ImGui::GetColorU32({ 0.2f,0.2f,0.2f,0.6f }), 2);
					ImGui::GetForegroundDrawList()->AddLine({ obj_br.x, obj_tl.y }, { obj_tl.x, obj_tl.y }, ImGui::GetColorU32({ 0.2f,0.2f,0.2f,0.6f }), 2);
				}

				if (viewIs2d) {
					if (editorCamera_i == 0) {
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
							startPos = object->transform->GetPosition();
						}
						// Проверка нажатия на ось X
						else if (ImGui::IsMouseHoveringRect(rectX.Min, rectX.Max) && ImGui::IsMouseClicked(0)) {
							draggingX = true;
							isItemClicked = false;
							grabDelta = Vector2(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y) - center;
							grabDelta.y = 0;
							startPos = object->transform->GetPosition();
						}
						// Проверка нажатия на ось Y
						else if (ImGui::IsMouseHoveringRect(rectY.Min, rectY.Max) && ImGui::IsMouseClicked(0)) {
							draggingY = true;
							isItemClicked = false;
							grabDelta = Vector2(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y) - center;
							grabDelta.x = 0;
							startPos = object->transform->GetPosition();
						}


						// Обрабатываем перетаскивание
						if (draggingXY && ImGui::IsMouseDragging(0)) {
							Vector2 delta(ImGui::GetIO().MousePos.x, ImGui::GetIO().MousePos.y);
							object->transform->SetGlobalPosition(camera->ScreenToWorld(-grabDelta + delta));
						}
						else if (draggingX && ImGui::IsMouseDragging(0)) {
							object->transform->SetGlobalX(camera->ScreenToWorld(-grabDelta + Vector2(ImGui::GetIO().MousePos.x, 0)).x);
						}
						else if (draggingY && ImGui::IsMouseDragging(0)) {
							object->transform->SetGlobalY(camera->ScreenToWorld(-grabDelta + Vector2(0, ImGui::GetIO().MousePos.y)).y);
						}

						// Сбрасываем флаги, если мышь отпущена
						if (ImGui::IsMouseReleased(0)) {
							if (draggingX || draggingY || draggingXY) {
								CommandHistory::ExecuteCommand(std::make_unique<MoveObject2DCommand>(object->GetUUID(), startPos, object->transform->GetPosition()));
							}
							startPos = 0;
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
					else if (editorCamera_i == 1) {
						auto top_left = camera->WorldToScreen(posByPivot - size_2);
						auto bottom_right = camera->WorldToScreen(posByPivot + size_2);

						// Определяем области для обработки клика
						ImRect rectTL({ top_left.x - 10,top_left.y - 10 }, { top_left.x + 10,top_left.y + 10 });
						ImRect rectTR({ bottom_right.x - 5,top_left.y - 5 }, { bottom_right.x + 5,top_left.y + 5 });
						ImRect rectBL({ top_left.x - 5,bottom_right.y - 5 }, { top_left.x + 5,bottom_right.y + 5 });
						ImRect rectBR({ bottom_right.x - 5,bottom_right.y - 5 }, { bottom_right.x + 5,bottom_right.y + 5 });

						ImRect rectT({ (top_left.x + bottom_right.x) / 2 - 10, top_left.y - 10 }, { (top_left.x + bottom_right.x) / 2 + 10,top_left.y + 10 });
						ImRect rectB({ (top_left.x + bottom_right.x) / 2 - 10, bottom_right.y - 10 }, { (top_left.x + bottom_right.x) / 2 + 10,bottom_right.y + 10 });
						ImRect rectL({ top_left.x - 10, (top_left.y + bottom_right.y) / 2 - 10 }, { top_left.x + 10, (top_left.y + bottom_right.y) / 2 + 10 });
						ImRect rectR({ bottom_right.x - 10, (top_left.y + bottom_right.y) / 2 - 10 }, { bottom_right.x + 10, (top_left.y + bottom_right.y) / 2 + 10 });

						static bool draggingTL = false;
						static bool draggingTR = false;
						static bool draggingBL = false;
						static bool draggingBR = false;

						static bool draggingL = false;
						static bool draggingT = false;
						static bool draggingR = false;
						static bool draggingB = false;

						static Vector2 grabDelta;

						if (ImGui::IsMouseHoveringRect(rectTL.Min, rectTL.Max) && ImGui::IsMouseClicked(0)) {
							draggingTL = true;
							isItemClicked = false;
							startPos = object->transform->GetPosition();
							startSize = object->transform->GetSize();
						}
						else if (ImGui::IsMouseHoveringRect(rectTR.Min, rectTR.Max) && ImGui::IsMouseClicked(0)) {
							draggingTR = true;
							isItemClicked = false;
							startPos = object->transform->GetPosition();
							startSize = object->transform->GetSize();
						}
						else if (ImGui::IsMouseHoveringRect(rectBL.Min, rectBL.Max) && ImGui::IsMouseClicked(0)) {
							draggingBL = true;
							isItemClicked = false;

						}
						else if (ImGui::IsMouseHoveringRect(rectBR.Min, rectBR.Max) && ImGui::IsMouseClicked(0)) {
							draggingBR = true;
							isItemClicked = false;
							startPos = object->transform->GetPosition();
							startSize = object->transform->GetSize();
						}
						else if (ImGui::IsMouseHoveringRect(rectT.Min, rectT.Max) && ImGui::IsMouseClicked(0)) {
							draggingT = true;
							isItemClicked = false;
							startPos = object->transform->GetPosition();
							startSize = object->transform->GetSize();
						}
						else if (ImGui::IsMouseHoveringRect(rectL.Min, rectL.Max) && ImGui::IsMouseClicked(0)) {
							draggingL = true;
							isItemClicked = false;
							startPos = object->transform->GetPosition();
							startSize = object->transform->GetSize();
						}
						else if (ImGui::IsMouseHoveringRect(rectR.Min, rectR.Max) && ImGui::IsMouseClicked(0)) {
							draggingR = true;
							isItemClicked = false;
							startPos = object->transform->GetPosition();
							startSize = object->transform->GetSize();
						}
						else if (ImGui::IsMouseHoveringRect(rectB.Min, rectB.Max) && ImGui::IsMouseClicked(0)) {
							draggingB = true;
							isItemClicked = false;
							startPos = object->transform->GetPosition();
							startSize = object->transform->GetSize();
						}

						auto io = ImGui::GetIO();

						// Обрабатываем перетаскивание
						if (draggingTL) {
							object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), ITransform::Point::LU);
						}
						else if (draggingTR) {
							object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), ITransform::Point::RU);
						}
						else if (draggingBR) {
							object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), ITransform::Point::RD);
						}
						else if (draggingBL) {
							object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), ITransform::Point::LD);
						}

						else if (draggingT) {
							object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), ITransform::Point::CU);
						}
						else if (draggingL) {
							object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), ITransform::Point::LC);
						}
						else if (draggingR) {
							object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), ITransform::Point::RC);
						}
						else if (draggingB) {
							object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), ITransform::Point::CD);
						}

						// Сбрасываем флаги, если мышь отпущена
						if (ImGui::IsMouseReleased(0)) {
							if (draggingTL || draggingTR || draggingBL || draggingBR || draggingT || draggingL || draggingR || draggingB)
							{
								CommandHistory::ExecuteCommand(std::make_unique<EditFrameObjectCommand>(object->GetUUID(), startPos, object->transform->GetPosition(), startSize, object->transform->GetSize()));
							}
							draggingTL = false;
							draggingTR = false;
							draggingBL = false;
							draggingBR = false;
							draggingT = false;
							draggingL = false;
							draggingR = false;
							draggingB = false;

						}

						// Рисуем круги
						drawList->AddCircleFilled({ top_left.x, top_left.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
						drawList->AddCircleFilled({ top_left.x, bottom_right.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
						drawList->AddCircleFilled({ bottom_right.x, top_left.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
						drawList->AddCircleFilled({ bottom_right.x, bottom_right.y }, 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));

						drawList->AddCircleFilled(rectT.GetCenter(), 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
						drawList->AddCircleFilled(rectL.GetCenter(), 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
						drawList->AddCircleFilled(rectR.GetCenter(), 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
						drawList->AddCircleFilled(rectB.GetCenter(), 5, ImGui::GetColorU32({ 0.9f,0.1f,0,1 }));
					}
					else if (editorCamera_i == 2) {
					}
				}
			}

			//if (isItemClicked) {
			//	auto objects = CastPointer(ScreenToWorld(MouseModule::GetMouseWindowPos()));
			//
			//	if (!objects.empty()) {
			//		Hierarchy::selectedObject = ABCDE(Hierarchy::selectedObject.lock(), objects);
			//	}
			//	else {
			//		Hierarchy::selectedObject.reset();
			//	}
			//}
		}
	}
	ImGui::End();
}

void EditorCamera::Update()
{
	if (target.expired()) return;

	GetGameObject()->transform->SetGlobalPosition(target.lock()->transform->GetGlobalPosition());

	//if (!viewIs2d) {
	//	auto curr_rot = view3d.GetRotation();
	//	view3d.SetRotation(Vector3(curr_rot.x + 0.1f, curr_rot.y + 0.05f, curr_rot.z + 0.01f));
	//}
}

//Vector3 glmVec3_to_Vector3(glm::vec3 const& v) {
//	return Vector3(v.x, v.y, v.z);
//}

Vector3 EditorCamera::TranslateUIPoint2WorldVector(Vector2 point)
{
	Vector2 normalizedScreenPos = point - imagePos - imageSize / 2;
	normalizedScreenPos.DivideTermWise(imageSize / 2);
	normalizedScreenPos.y *= -1;

	glm::vec4 ray_clip(normalizedScreenPos.x, normalizedScreenPos.y, -1.0f, 1.0f); // -1 по Z (near plane)

	glm::vec4 ray_eye = glm::inverse(view3d.GetProjectionMatrix()) * ray_clip;
	ray_eye = glm::vec4(ray_eye.x, ray_eye.y, -1.0f, 0.0f); // направление (w = 0)

	glm::vec3 ray_world = glm::normalize(glm::vec3(glm::inverse(view3d.GetViewMatrix()) * ray_eye));

	return Vector3(ray_world.x, ray_world.y, ray_world.z);
}


void ObjectTransformer::OnClickOnViewport(MouseData md)
{
	if (axes_selected & 0b1) return;

	auto lock = cam.lock();

	if (!lock->viewIs2d)
	{
		if (!Hierarchy::selectedObject.expired())
		{
			auto& transform = Hierarchy::selectedObject.lock()->transform;

			const Vector3 ray_dir = lock->TranslateUIPoint2WorldVector(md.windowPosition);
			const Vector3 obj_center = transform->GetGlobalPosition3D();
			const Vector3 cam_center = lock->view3d.GetPosition();

			float length = sqrtf((cam_center - obj_center).Length());
			const float axis_length = this->axis_length * axis_camera_scale * length;
			const float axis_width_2 = this->axis_width_2 * axis_camera_scale * length;


			Cube cube_xyz({ obj_center.x - axis_width_2, obj_center.y - axis_width_2, obj_center.z - axis_width_2 }, { obj_center.x + axis_width_2, obj_center.y + axis_width_2, obj_center.z + axis_width_2 });
			Cube cube_x({ obj_center.x, obj_center.y - axis_width_2, obj_center.z - axis_width_2 }, { obj_center.x + axis_length, obj_center.y + axis_width_2, obj_center.z + axis_width_2 });
			Cube cube_y({ obj_center.x - axis_width_2, obj_center.y, obj_center.z - axis_width_2 }, { obj_center.x + axis_width_2, obj_center.y + axis_length, obj_center.z + axis_width_2 });
			Cube cube_z({ obj_center.x - axis_width_2, obj_center.y - axis_width_2, obj_center.z }, { obj_center.x + axis_width_2, obj_center.y + axis_width_2, obj_center.z + axis_length });

			float dist;

			if (RayIntersectsAABB(cam_center, ray_dir, cube_xyz, dist))
			{
				return;
			}
			if (RayIntersectsAABB(cam_center, ray_dir, cube_x, dist))
			{
				return;
			}
			if (RayIntersectsAABB(cam_center, ray_dir, cube_y, dist))
			{
				return;
			}
			if (RayIntersectsAABB(cam_center, ray_dir, cube_z, dist))
			{
				return;
			}
		}
	}

	std::list<std::weak_ptr<GameObject>> objects;

	if (!lock->viewIs2d)
	{
		const Vector3 ray_world = lock->TranslateUIPoint2WorldVector(md.windowPosition);

		const Vector3 cam_pos = lock->view3d.GetPosition();

		objects = CastPointer3D(cam_pos, ray_world);
	}
	else
	{
		objects = CastPointer(lock->ScreenToWorld(MouseModule::GetMouseWindowPos()));
	}

	if (!objects.empty()) {
		Hierarchy::selectedObject = ABCDE(Hierarchy::selectedObject.lock(), objects);
	}
	else {
		Hierarchy::selectedObject.reset();
	}
}

void ObjectTransformer::OnMoveMouse(MouseData md, bool viewport_contains_pointer)
{
	if (!viewport_contains_pointer && !(axes_selected & 0b1)) return;
	auto lock = cam.lock();

	if (lock->viewIs2d) {
		//if (md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Press) {
		//	go->transform->Move(ScreenToWorld(0) - ScreenToWorld(md.delta));
		//	cameraGrabbed = true;
		//}
		//else if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Release) {
		//	cameraGrabbed = false;
		//}
	}
	else {
		if (!Hierarchy::selectedObject.expired())
		{
			std::shared_ptr<GameObject> obj = Hierarchy::selectedObject.lock();
			auto& transform = obj->transform;

			const Vector3 ray_dir = lock->TranslateUIPoint2WorldVector(md.windowPosition);
			const Vector3 obj_center = transform->GetGlobalPosition3D();
			//Vector3 obj_rot = transform->GetRotation3D();
			const Vector3 cam_center = lock->view3d.GetPosition();

			float length = sqrtf((cam_center - obj_center).Length());
			const float axis_length = this->axis_length * axis_camera_scale * length;
			const float axis_width_2 = this->axis_width_2 * axis_camera_scale * length;


			Cube cube_xyz({ obj_center.x - axis_width_2, obj_center.y - axis_width_2, obj_center.z - axis_width_2 }, { obj_center.x + axis_width_2, obj_center.y + axis_width_2, obj_center.z + axis_width_2 });
			Cube cube_x({ obj_center.x, obj_center.y - axis_width_2, obj_center.z - axis_width_2 }, { obj_center.x + axis_length, obj_center.y + axis_width_2, obj_center.z + axis_width_2 });
			Cube cube_y({ obj_center.x - axis_width_2, obj_center.y, obj_center.z - axis_width_2 }, { obj_center.x + axis_width_2, obj_center.y + axis_length, obj_center.z + axis_width_2 });
			Cube cube_z({ obj_center.x - axis_width_2, obj_center.y - axis_width_2, obj_center.z }, { obj_center.x + axis_width_2, obj_center.y + axis_width_2, obj_center.z + axis_length });

			float dist;
			if (!(axes_selected & 0b1) && md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Press)
			{
				obj_start_pos = transform->GetPosition3D();
				if (RayIntersectsAABB(cam_center, ray_dir, cube_xyz, dist))
				{
					axes_selected = Axis::X | Axis::Y | Axis::Z;
					plane_normal = cam_center - obj_center;
					plane_normal.SetNormalize();
					plane_pos = obj_center;
					grab_compensation = obj_center - (cam_center + ray_dir * dist);
				}
				else if (RayIntersectsAABB(cam_center, ray_dir, cube_x, dist))
				{
					axes_selected = Axis::O | Axis::X;
					plane_normal = cam_center - obj_center;
					plane_normal.x = 0;
					plane_normal.SetNormalize();
					plane_pos = obj_center;
					grab_compensation = obj_center - (cam_center + ray_dir * dist);
				}
				else if (RayIntersectsAABB(cam_center, ray_dir, cube_y, dist))
				{
					axes_selected = Axis::O | Axis::Y;
					plane_normal = cam_center - obj_center;
					plane_normal.y = 0;
					plane_normal.SetNormalize();
					plane_pos = obj_center;
					grab_compensation = obj_center - (cam_center + ray_dir * dist);
				}
				else if (RayIntersectsAABB(cam_center, ray_dir, cube_z, dist))
				{
					axes_selected = Axis::O | Axis::Z;
					plane_normal = cam_center - obj_center;
					plane_normal.z = 0;
					plane_normal.SetNormalize();
					plane_pos = obj_center;
					grab_compensation = obj_center - (cam_center + ray_dir * dist);
				}
			}

			if (md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Release)
			{
				if (axes_selected & 0b1) {
					CommandHistory::ExecuteCommand(std::make_unique<MoveObject3DCommand>(obj->GetUUID(), obj_start_pos, obj->transform->GetPosition3D()));
				}
				axes_selected = Axis::O | Axis::O;
			}

			if (md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Press)
			{
				Vector3 res = RayIntersectsPlane(cam_center, ray_dir, plane_normal, plane_pos);
				res += grab_compensation;
				res = Vector3(roundf(res.x / 10.f), roundf(res.y / 10.f), roundf(res.z / 10.f)) * 10.f;

				switch (axes_selected)
				{
				case 0b1111:
					transform->SetGlobalPosition(res);
					break;
				case 0b0011:
					transform->SetGlobalX(res.x);
					break;
				case 0b0101:
					transform->SetGlobalY(res.y);
					break;
				case 0b1001:
					transform->SetGlobalZ(res.z);
					break;
				}
			}
		}
	}
}

void EditorCamera::OnMouseButton(MouseData md)
{
	if (!is_active_window) return;
	if (md.keys[(size_t)MouseData::MouseButton::Left] != MouseData::ButtonState::Press) return;
	if (!GetActive()) return;
	//auto go = GetGameObject();
	//if (!go) return;
	
	bool contains{ md.windowPosition.AllMoreEqThan(imagePos) && md.windowPosition.AllLessEqThan(imagePos + imageSize) };

	if (!contains) return;

	objectTransformer.OnClickOnViewport(md);
}

void EditorCamera::OnMouseMove(MouseData md)
{
	if (!is_active_window) return;
	if (!GetActive()) return;
	auto go = GetGameObject();
	if (!go) return;

	bool contains{ md.windowPosition.AllMoreEqThan(imagePos) && md.windowPosition.AllLessEqThan(imagePos + imageSize) };

	

	if (cameraGrabbed || !cameraGrabbed && contains)
	{
		if (viewIs2d) {
			if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Press) {
				go->transform->Move(ScreenToWorld(0) - ScreenToWorld(md.delta));
				cameraGrabbed = true;
			}
			else if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Release) {
				cameraGrabbed = false;
			}
		}
		else {
			if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Press) {
				static Vector2 rot;
				//view3d.AddRotation(Vector3(md.delta.y / 200.f, md.delta.x / 200.f, 0));
				rot += md.delta / 200.f;
				view3d.SetRotation(Vector3(-rot.y, rot.x, 0));
				//std::cout << std::format("Rotation: x:{:>3}, y:{:>3}, z:{:>3}\n", rot.y / 3.141592 * 180, rot.x / 3.141592 * 180, 0 / 3.141592 * 180);
				cameraGrabbed = true;
			}
			else if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Release) {
				cameraGrabbed = false;
			}
		}
	}

	objectTransformer.OnMoveMouse(md, contains);
}



void EditorCamera::OnMouseWheel(MouseData md)
{
	if (viewIs2d) {

		if (!is_active_window) return;
		if (!GetActive()) return;
		auto go = GetGameObject();

		bool contains{ md.windowPosition.AllMoreEqThan(imagePos) && md.windowPosition.AllLessEqThan(imagePos + imageSize) };

		if (!contains) return;

		float delta{ KeyboardModule::IsKeyPressed(Keyboard::Key::Control) ? 0.02f : 0.08f };
		if (md.wheel.y < 0) delta *= -1;

		float newScale = view2d.GetScale() * (1 + delta);

		if (newScale < 0.001f) newScale = 0.001f;
		if (newScale > 1000.f) newScale = 1000.f;

		view2d.ZoomToPoint(newScale, -NormalizePointOnScreen(md.windowPosition));
		go->transform->SetGlobalPosition(view2d.GetPosition());
	}
}

void EditorCamera::OnKeyboardKeyPress(KeysData md)
{
	if (!viewIs2d) {
		if (!is_active_window) return;
		if (!GetActive()) return;

		const float _speed = updateTime.DeltaTimeSeconds() * speed;

		Vector3 pos
		{
			(float)md.keys.contains(Keyboard::Key::D) - (float)md.keys.contains(Keyboard::Key::A),
			(float)md.keys.contains(Keyboard::Key::Q) - (float)md.keys.contains(Keyboard::Key::E),
			(float)md.keys.contains(Keyboard::Key::W) - (float)md.keys.contains(Keyboard::Key::S)
		};

		pos.SetNormalize();

		pos *= _speed * 100; // перевод м/с в мм/с 

		if(pos.x || pos.y || pos.z) view3d.Move(pos);
	}
}

void EditorCamera::Awake() {
	auto go = gameObject.lock();

	instances.emplace_front(this);
	index = instances.begin();

	objectTransformer.cam = GetSharedPtr<EditorCamera>();

	camera_sub += MouseModule::onMouseMove.Add(this, &EditorCamera::OnMouseMove);
	camera_sub += MouseModule::onMouseWheel.Add(this, &EditorCamera::OnMouseWheel);
	camera_sub += MouseModule::onMousePress.Add(this, &EditorCamera::OnMouseButton);
	camera_sub += KeyboardModule::onAnyKeysPress.Add(this, &EditorCamera::OnKeyboardKeyPress);
}

void EditorCamera::OnDestroy() {
	instances.erase(index);
}

void EditorCamera::SetHeight(float h) {
	if (viewIs2d) {
		view2d.SetHeight(h);
		GetGameObject()->transform->SetSize(view2d.GetSize());
	}
}

void EditorCamera::SetScale(float s)
{
	if (viewIs2d) {
		if (s < 0.001f) s = 0.001f;
		if (s > 1000.f) s = 1000.f;
		view2d.SetScale(s);
	}
}

std::shared_ptr<EditorCamera> EditorCamera::GetActiveCamera()
{
	return instances.empty() ? nullptr : instances.front()->GetSharedPtr<EditorCamera>();
}

View2D EditorCamera::GetView()
{
	return view2d;
}

View3D EditorCamera::GetView3D()
{
	return view3d;
}

void EditorCamera::GoToObject(std::shared_ptr<GameObject> obj)
{
	auto go = instances.front()->GetSharedPtr<EditorCamera>();
	if (!go) return;

	if (go->viewIs2d) {
		float newScale = 1;
		if (obj->transform->GetHeight() != 0) {
			newScale = std::clamp(go->view2d.GetHeight() / obj->transform->GetHeight() / 2, 0.01f, 10000.f);
		}
		go->view2d.SetScale(go->scale = newScale);
	}
	go->GetGameObject()->transform->SetGlobalPosition(obj->transform->GetGlobalPosition());
}

void EditorCamera::TurnOn2d()
{
	viewIs2d = true;
}

void EditorCamera::TurnOn3d()
{
	viewIs2d = false;
}

void EditorCamera::Render()
{
	if (!GetActive()) return;

	renderTarget->Clear(bgColor);

	if (viewIs2d) {
		Vector2 size = view2d.GetSize();
		Vector2 pos = view2d.GetPosition();

		{
			Vector2 rsize = size / view2d.GetScale();
			Draft draft;
			draft.SetColor(bgColor);
			draft.DrawRect(pos, rsize + Vector2{ 1,1 });

			if (gridVisible)
			{
				float
					left = pos.x - rsize.x / 2,
					right = pos.x + rsize.x / 2,
					top = pos.y - rsize.y / 2,
					bottom = pos.y + rsize.y / 2;

				float max_size = std::max(rsize.x, rsize.y);

				int min_size = 25;
				float k = int(max_size / min_size / 10); // псевдо квадратичный уровень детализации
				if (!k) k = 1;
				// k = (1,2,3,...,inf)

				int lod = 1 + int(log2f(k)); // уровень детализации
				float percent_lod = log2f(max_size / min_size / 10.f) - int(log2f(k));

				// lod = (1,2,3,...,inf)

				// Basic
				int real_cell_size = (int)powf(2, lod) * min_size;

				float start_x = (int(left / real_cell_size)) * real_cell_size;
				float start_y = (int(top / real_cell_size)) * real_cell_size;

				int count_x = int(rsize.x / real_cell_size) + 1;
				int count_y = int(rsize.y / real_cell_size) + 1;

				// Additional
				int ad_real_cell_size = (int)powf(2, lod - 1) * min_size;

				float ad_start_x = (int(left / ad_real_cell_size)) * ad_real_cell_size;
				float ad_start_y = (int(top / ad_real_cell_size)) * ad_real_cell_size;

				int ad_count_x = int(rsize.x / ad_real_cell_size) + 1;
				int ad_count_y = int(rsize.y / ad_real_cell_size) + 1;

				/*static int old_lod{ 0 };
				if (old_lod != lod) {
					old_lod = lod;
					std::cout << "-------------\n";
					std::cout << "Size: " << max_size << '\n';
					std::cout << "New lod: " << lod << '\n';
					std::cout << "New cell size: " << real_cell_size << '\n';
					std::cout << "New count x: " << count_x << '\n';
					std::cout << "New count y: " << count_y << '\n';
					std::cout << "-------------\n";
					std::cout << "-------------\n";
				}*/

				draft.SetColor({ 1.0f, 1.0f, 1.0f, 0.5f });
				for (int i = 0; i <= count_x; i++)
				{
					draft.DrawLine({ start_x + real_cell_size * i, top }, { start_x + real_cell_size * i, bottom });
				}
				for (int i = 0; i <= count_y; i++)
				{
					draft.DrawLine({ left, start_y + real_cell_size * i }, { right, start_y + real_cell_size * i });
				}

				draft.SetColor({ 1.0f, 1.0f, 1.0f, (1.f - percent_lod) / 2.f });
				for (int i = 0; i <= ad_count_x; i++)
				{
					draft.DrawLine({ ad_start_x + ad_real_cell_size * i, top }, { ad_start_x + ad_real_cell_size * i, bottom });
				}
				for (int i = 0; i <= ad_count_y; i++)
				{
					draft.DrawLine({ left, ad_start_y + ad_real_cell_size * i }, { right, ad_start_y + ad_real_cell_size * i });
				}
			}
			DrawDraft(draft);
		}
	}

	glEnable(GL_DEPTH_TEST);
	{ // 2D
		EventController::CallAllComponents<GraphicComponent>(
			[this](std::shared_ptr<GraphicComponent> comp)
			{
				comp->GraphicUpdate();
				if (comp->va->Empty()) return;
				Draw(comp->va, comp->rs);
			});
	}
	
	{ // 3D
		EventController::CallAllComponents<GraphicComponent>(
			[this](std::shared_ptr<GraphicComponent> comp)
			{
				comp->Graphic3dUpdate();
				if (comp->va3d->Empty()) return;
				Draw(comp->va3d, comp->rs);
			});
	}
	glDisable(GL_DEPTH_TEST);

	{

		Draft draft;
		EventController::CallAllComponents<GraphicComponent>(
			[this, &draft](std::shared_ptr<GraphicComponent> comp)
			{
				if (comp.get() != this)
				{
					comp->OnDraft(draft);
				}
			}
		);
		Collider::OnDraftColliders(draft);
		DrawDraft(draft);
	}

	DrawControls();
}

void EditorCamera::RenderAll()
{
	instances.front()->Render();
}


Vector2 EditorCamera::WorldToScreen(const Vector2& worldPos) const
{
	glm::mat4 viewProjMatrix;

	if (viewIs2d) {
		// Получаем матрицу вида-проекции (важен порядок умножения!)
		viewProjMatrix = view2d.GetProjectionMatrix() * view2d.GetViewMatrix();
	}
	else {
		// Получаем матрицу вида-проекции (важен порядок умножения!)
		viewProjMatrix = view3d.GetProjectionMatrix() * view3d.GetViewMatrix();
	}

	// Применяем преобразование к мировой позиции
	glm::vec4 clipSpacePos = viewProjMatrix * glm::vec4(worldPos.x, worldPos.y, 0.0f, 1.0f);

	// Преобразуем в NDC (Normalized Device Coordinates)
	glm::vec3 ndcPos = glm::vec3(clipSpacePos) / clipSpacePos.w;

	// Преобразуем NDC в экранные координаты
	Vector2 screenPos;
	screenPos.x = ((ndcPos.x + 1.0f) * 0.5f * imageSize.x) + imagePos.x;
	screenPos.y = ((1.0f - ndcPos.y) * 0.5f * imageSize.y) + imagePos.y;

	return screenPos;
}

Vector2 EditorCamera::WorldToScreen3D(const Vector3& worldPos) const
{
	glm::mat4 viewProjMatrix;

	if (viewIs2d) {
		// Получаем матрицу вида-проекции (важен порядок умножения!)
		viewProjMatrix = view2d.GetProjectionMatrix() * view2d.GetViewMatrix();
	}
	else {
		// Получаем матрицу вида-проекции (важен порядок умножения!)
		viewProjMatrix = view3d.GetProjectionMatrix() * view3d.GetViewMatrix();
	}

	// Применяем преобразование к мировой позиции
	glm::vec4 clipSpacePos = viewProjMatrix * glm::vec4(worldPos.x, worldPos.y, worldPos.z, 1.0f);

	// Преобразуем в NDC (Normalized Device Coordinates)
	glm::vec3 ndcPos = glm::vec3(clipSpacePos) / clipSpacePos.w;

	// Преобразуем NDC в экранные координаты
	Vector2 screenPos;
	screenPos.x = ((ndcPos.x + 1.0f) * 0.5f * imageSize.x) + imagePos.x;
	screenPos.y = ((1.0f - ndcPos.y) * 0.5f * imageSize.y) + imagePos.y;

	return screenPos;
}

Vector2 EditorCamera::ScreenToWorld(const Vector2& screenPos) const
{
	Vector2 normalizedScreenPos = screenPos - imagePos - imageSize / 2;
	normalizedScreenPos.DivideTermWise(imageSize / 2);
	normalizedScreenPos.y *= -1;
	glm::highp_vec4 res;
	if (viewIs2d) {
		res = glm::inverse(view2d.GetProjectionMatrix() * view2d.GetViewMatrix()) * glm::vec4(normalizedScreenPos.x, normalizedScreenPos.y, 0, 1);
	}
	else {
		res = glm::inverse(view3d.GetProjectionMatrix() * view3d.GetViewMatrix()) * glm::vec4(normalizedScreenPos.x, normalizedScreenPos.y, 0, 1);
	}
	
	return Vector2(res.x, res.y);
}

Vector3 EditorCamera::ScreenToWorld3D(const Vector2& screenPos) const
{
	Vector2 normalizedScreenPos = screenPos - imagePos - imageSize / 2;
	normalizedScreenPos.DivideTermWise(imageSize / 2);
	normalizedScreenPos.y *= -1;
	glm::highp_vec4 res;
	if (viewIs2d) {
		res = glm::inverse(view2d.GetProjectionMatrix() * view2d.GetViewMatrix()) * glm::vec4(normalizedScreenPos.x, normalizedScreenPos.y, 0, 1);
	}
	else {
		res = glm::inverse(view3d.GetProjectionMatrix() * view3d.GetViewMatrix()) * glm::vec4(normalizedScreenPos.x, normalizedScreenPos.y, 0, 1);
	}

	return Vector3(res.x, res.y, res.z);
}

Vector2 EditorCamera::NormalizePointOnScreen(const Vector2& screenPos) const
{
	Vector2 normalizedScreenPos = screenPos - imagePos - imageSize / 2;
	normalizedScreenPos.DivideTermWise(imageSize / 2);
	normalizedScreenPos.y *= -1;

	return normalizedScreenPos;
}








void EditorCamera::Draw(std::shared_ptr<Vertex2DArray> const& va, RenderStates rs)
{
	if (viewIs2d) {
		Vector2 newPos = gameObject.lock()->transform->GetGlobalPosition();
		if (oldPos != newPos) {
			oldPos = newPos;
			view2d.SetPosition(newPos);
		}
		Vector2i newSize = renderTarget->GetSize();
		if (oldSize.x != newSize.x || oldSize.y != newSize.y) {
			oldSize = newSize;
			view2d.SetAspectRatio(float(newSize.x) / newSize.y);
		}
	}
	else {
	}

	if (!rs.texture) {
		rs.texture = RenderStates::GetDefaultTexture();
	}

	renderTarget->BindAsRenderTarget();

	if (!rs.material)
	{
		if (!rs.shader) {
			rs.shader = RenderStates::GetDefaultShader();
		}

		rs.shader->Use();
		rs.shader->SetUniform("model", glm::mat4(1));
		if (viewIs2d) {
			rs.shader->SetUniform("projview", view2d.GetProjectionMatrix() * view2d.GetViewMatrix());
		}
		else {
			rs.shader->SetUniform("projview", view3d.GetProjectionMatrix() * view3d.GetViewMatrix());
		}
		if(rs.shader->HasUniform("u_time"))
			rs.shader->SetUniform("u_time", totalTime.DeltaTimeForNow().count() / 1'000'000'000.f);
	}
	else
	{
		rs.material->Bind();
		rs.material->shader->SetUniform("model", glm::mat4(1));
		if (viewIs2d) {
			rs.material->shader->SetUniform("projview", view2d.GetProjectionMatrix() * view2d.GetViewMatrix());
		}
		else {
			rs.material->shader->SetUniform("projview", view3d.GetProjectionMatrix() * view3d.GetViewMatrix());
		}
	}

	glActiveTexture(GL_TEXTURE0);
	rs.texture->Bind();

	va->Draw();

	renderTarget->BindAsRenderTarget(false);
}

void EditorCamera::Draw(std::shared_ptr<Vertex3DArray> const& va, RenderStates rs)
{
	if (viewIs2d) {
		Vector2 newPos = gameObject.lock()->transform->GetGlobalPosition();
		if (oldPos != newPos) {
			oldPos = newPos;
			view2d.SetPosition(newPos);
		}
		Vector2i newSize = renderTarget->GetSize();
		if (oldSize.x != newSize.x || oldSize.y != newSize.y) {
			oldSize = newSize;
			view2d.SetAspectRatio(float(newSize.x) / newSize.y);
		}
	}
	else {
	}

	if (!rs.shader) {
		rs.shader = RenderStates::GetDefaultShader3D();
	}

	rs.shader->SetUniform("u_has_texture1", !!rs.normal);
	rs.shader->SetUniform("u_has_texture2", !!rs.roughness);
	rs.shader->SetUniform("u_has_texture3", !!rs.metallic);
	rs.shader->SetUniform("u_has_texture4", !!rs.ao);
	rs.shader->SetUniform("u_time", totalTime.DeltaTimeForNow().count() / 1'000'000'000.f);
	
	if (!rs.texture) {
		rs.texture = RenderStates::GetDefaultTexture();
	}
	if (!rs.normal) {
		rs.normal = RenderStates::GetDefaultTexture();
	}
	if (!rs.roughness) {
		rs.roughness = RenderStates::GetDefaultTexture();
	}
	if (!rs.metallic) {
		rs.metallic = RenderStates::GetDefaultTexture();
	}
	if (!rs.ao) {
		rs.ao = RenderStates::GetDefaultTexture();
	}

	renderTarget->BindAsRenderTarget();

	glm::mat4 transform{ 1 };
	transform = glm::translate(transform, glm::vec3(rs.worldPosition.x, rs.worldPosition.y, rs.worldPosition.z));
	transform = glm::scale(transform, glm::vec3(rs.scale.x, rs.scale.y, rs.scale.z));
	// Вращение по X
	transform = glm::rotate(transform, rs.rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
	// Вращение по Y
	transform = glm::rotate(transform, rs.rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
	// Вращение по Z
	transform = glm::rotate(transform, rs.rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));

	if (!rs.material)
	{
		rs.shader->Use();
		rs.shader->SetUniform("u_model", transform);
		if (viewIs2d) {
			rs.shader->SetUniform("u_projview", view2d.GetProjectionMatrix() * view2d.GetViewMatrix());
		}
		else {
			rs.shader->SetUniform("u_projview", view3d.GetProjectionMatrix() * view3d.GetViewMatrix());
			
			rs.shader->SetUniform("u_cameraPos",view3d.GetGlmPosition());
		}
		
	}
	else
	{
		rs.material->Bind();
		rs.material->shader->SetUniform("u_model", transform);
		if (viewIs2d) {
			rs.material->shader->SetUniform("u_projview", view2d.GetProjectionMatrix() * view2d.GetViewMatrix());
		}
		else {
			rs.material->shader->SetUniform("u_projview", view3d.GetProjectionMatrix() * view3d.GetViewMatrix());
			rs.shader->SetUniform("u_cameraPos", view3d.GetGlmPosition());
		}
	}

	glActiveTexture(GL_TEXTURE0);
	rs.texture->Bind();

	glActiveTexture(GL_TEXTURE1);
	rs.normal->Bind();
	rs.shader->SetUniform("u_texture1", 1);

	glActiveTexture(GL_TEXTURE2);
	rs.roughness->Bind();
	rs.shader->SetUniform("u_texture2", 2);

	glActiveTexture(GL_TEXTURE3);
	rs.metallic->Bind();
	rs.shader->SetUniform("u_texture3", 3);

	glActiveTexture(GL_TEXTURE4);
	rs.ao->Bind();
	rs.shader->SetUniform("u_texture4", 4);

	va->Draw();

	renderTarget->BindAsRenderTarget(false);
}

void EditorCamera::DrawDraft(Draft const& draft)
{
	if (viewIs2d) {
		Vector2 newPos = gameObject.lock()->transform->GetGlobalPosition();
		if (oldPos != newPos) {
			oldPos = newPos;
			view2d.SetPosition(newPos);
		}
		Vector2i newSize = renderTarget->GetSize();
		if (oldSize.x != newSize.x || oldSize.y != newSize.y) {
			oldSize = newSize;
			view2d.SetAspectRatio(float(newSize.x) / newSize.y);
		}
	}
	else {
	}

	auto& defaultTexture = RenderStates::GetDefaultTexture();

	renderTarget->BindAsRenderTarget();

	glm::mat4 view2d_mat = view2d.GetProjectionMatrix() * view2d.GetViewMatrix();
	glm::mat4 view3d_mat = view3d.GetProjectionMatrix() * view3d.GetViewMatrix();

	glActiveTexture(GL_TEXTURE0);
	for (auto& frame : draft.Iterate()) 
	{
		glm::mat4 transform{ 1 };
		transform = glm::translate(transform, glm::vec3(frame.position.x, frame.position.y, frame.position.z));
		transform = glm::scale(transform, glm::vec3(frame.scale.x, frame.scale.y, frame.scale.z));
		// Вращение по X
		transform = glm::rotate(transform, frame.rotation.x, glm::vec3(1.0f, 0.0f, 0.0f));
		// Вращение по Y
		transform = glm::rotate(transform, frame.rotation.y, glm::vec3(0.0f, 1.0f, 0.0f));
		// Вращение по Z
		transform = glm::rotate(transform, frame.rotation.z, glm::vec3(0.0f, 0.0f, 1.0f));
		if (frame.lookAtCamera && !viewIs2d) transform *= view3d.GetGlmRotation();
		
		std::shared_ptr<Shader> shader;
		if (frame.va) {
			shader = RenderStates::GetDefaultShader();
		}
		else {
			shader = RenderStates::GetDefaultShader3D();
		}

		shader->Use();
		shader->SetUniform("model", transform);
		
		if (viewIs2d)
		{
			shader->SetUniform("projview", view2d_mat);
		}
		else {
			shader->SetUniform("projview", view3d_mat);
		}

		if (frame.texture) {
			frame.texture->Bind();
		}
		else {
			defaultTexture->Bind();
		}

		if (frame.va) {
			frame.va->Draw();
		}
		else {
			frame.va3d->Draw();
		}
	}
	renderTarget->BindAsRenderTarget(false);
}

void EditorCamera::DrawControls()
{
	if (Hierarchy::selectedObject.expired()) return;

	if(!viewIs2d)
	{
		std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();
		auto& transform = object->transform;
		const Vector3 obj_center = transform->GetGlobalPosition3D();
		const Vector3 cam_center = view3d.GetPosition();
		auto size = transform->GetSize3D();
		float length = sqrtf((cam_center - obj_center).Length());
		const float axis_len = objectTransformer.axis_length * objectTransformer.axis_camera_scale * length;
		const float axis_w = objectTransformer.axis_width * objectTransformer.axis_camera_scale * length;

		{
			Draft d;

			// X
			d.SetColor(RGBA(1.0f, 0.1f, 0.1f, 1.0f));
			d.DrawLine(obj_center, axis_len, Vector3(0,0,0), axis_w);

			// Y
			d.SetColor(RGBA(0.1f, 1.0f, 0.1f, 1.0f));
			d.DrawLine(obj_center, axis_len, Vector3(0,0,90), axis_w);
			
			// Z
			d.SetColor(RGBA(0.1f, 0.1f, 1.0f, 1.0f));
			d.DrawLine(obj_center, axis_len, Vector3(0,-90,0), axis_w);

			// Center
			d.SetColor(RGBA(.5f, 0.5f, 0.5f, 1.0f));
			d.DrawCube(obj_center, Vector3(axis_w+1));

			DrawDraft(d);
		}

		{
			Draft d;
			d.SetColor(RGBA::Red);
			d.DrawCubeFrame(obj_center, size + 1);

			glLineWidth(2);

			glEnable(GL_DEPTH_TEST);
			DrawDraft(d);
			glDisable(GL_DEPTH_TEST);

			glLineWidth(1);
		}

		
	}

}

void EditorCamera::SetterHeight(float h)
{
	view2d.SetHeight(h);
	GetGameObject()->transform->SetSize(view2d.GetSize());
}

float EditorCamera::GetterHeight()
{
	return view2d.GetHeight();
}

void EditorCamera::SetterRotation(float r)
{
	view2d.SetRotation(r);
}

float EditorCamera::GetterRotation()
{
	return view2d.GetRotation();
}

void EditorCamera::SetterScale(float s)
{
	view2d.SetScale(s);
}

float EditorCamera::GetterScale()
{
	return view2d.GetScale();
}

ObjectTransformer::Axes operator|(ObjectTransformer::Axis left, ObjectTransformer::Axis right)
{
	return ObjectTransformer::Axes(left) | ObjectTransformer::Axes(right);
}

ObjectTransformer::Axes operator|(ObjectTransformer::Axes left, ObjectTransformer::Axis right)
{
	return left | ObjectTransformer::Axes(right);
}
