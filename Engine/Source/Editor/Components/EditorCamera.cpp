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

class MoveObjectCommand : public ICommand {
public:
	MoveObjectCommand(std::string uuid, const Vector2& from, const Vector2& to)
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

extern std::weak_ptr<GameObject> ABCDE(std::weak_ptr<GameObject> obj, std::list<std::weak_ptr<GameObject>> const& objects);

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

			static int i = 0;
			ImGui::RadioButton("Move##GameWindow", &i, 0);
			ImGui::RadioButton("Frame##GameWindow", &i, 1);
			ImGui::RadioButton("Rotate##GameWindow", &i, 2);

			//ImGui::PopStyleVar(3); // Возвращаем значения стилей обратно

			static Vector2 startPos; ///////////
			static Vector2 startSize; ///////////

			if (!Hierarchy::selectedObject.expired()) {
				std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();
				Vector2 center = object->transform->GetGlobalPosition(Transform::Point::CC);
				std::shared_ptr<EditorCamera> camera = this->GetSharedPtr<EditorCamera>();
				if (!camera) {
					Logger::LogErrLST("Camera not found");
					ImGui::End();
					return;
				}
				center = camera->WorldToScreen(center);
				ImDrawList* drawList = ImGui::GetForegroundDrawList();

				{
					Vector2 obj_tl = object->transform->GetGlobalPosition(Transform::Point::LU);
					Vector2 obj_br = object->transform->GetGlobalPosition(Transform::Point::RD);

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

				if (i == 0) {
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
							CommandHistory::ExecuteCommand(std::make_unique<MoveObjectCommand>(object->GetUUID(), startPos, object->transform->GetPosition()));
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
				else if (i == 1) {
					auto top_left = camera->WorldToScreen(object->transform->GetGlobalPosition(Transform::Point::LU));
					auto bottom_right = camera->WorldToScreen(object->transform->GetGlobalPosition(Transform::Point::RD));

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
						object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::LU);
					}
					else if (draggingTR) {
						object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::RU);
					}
					else if (draggingBR) {
						object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::RD);
					}
					else if (draggingBL) {
						object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::LD);
					}

					else if (draggingT) {
						object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::CU);
					}
					else if (draggingL) {
						object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::LC);
					}
					else if (draggingR) {
						object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::RC);
					}
					else if (draggingB) {
						object->transform->SetGlobalBorderPosition(camera->ScreenToWorld({ io.MousePos.x, io.MousePos.y }), Transform::Point::CD);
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
				else if (i == 2) {
				}
			}

			if (isItemClicked) {
				auto objects = CastPointer(ScreenToWorld(MouseModule::GetMouseWindowPos()));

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

void EditorCamera::Update()
{
	if (target.expired()) return;

	GetGameObject()->transform->SetGlobalPosition(target.lock()->transform->GetGlobalPosition());
}

void EditorCamera::OnMouseButton(MouseData md)
{
	//if (!is_active_window) return;
	//if (md.keys[(size_t)MouseData::MouseButton::Middle] != MouseData::ButtonState::Press) return;
	//if (!GetActive()) return;
	//auto go = GetGameObject();
	//if (!go) return;
	//
	//this->view.SetScale(this->scale = 1.f);
	//go->transform->SetGlobalPosition(0);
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
		if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Press) {
			go->transform->Move(ScreenToWorld(0) - ScreenToWorld(md.delta));
			cameraGrabbed = true;
		}
		else if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Release) {
			cameraGrabbed = false;
		}
	}
}

void EditorCamera::OnMouseWheel(MouseData md)
{
	if (!is_active_window) return;
	if (!GetActive()) return;
	auto go = GetGameObject();
	 
	bool contains{ md.windowPosition.AllMoreEqThan(imagePos) && md.windowPosition.AllLessEqThan(imagePos + imageSize) };

	if (!contains) return;
	
	float delta{ KeyboardModule::IsKeyPressed(Keyboard::Key::Control) ? 0.02f : 0.08f };
	if (md.wheel < 0) delta *= -1;

	float newScale = view.GetScale() * (1 + delta);

	if (newScale < 0.001f) newScale = 0.001f;
	if (newScale > 1000.f) newScale = 1000.f;

	view.ZoomToPoint(newScale, -NormalizePointOnScreen(md.windowPosition));
	go->transform->SetGlobalPosition(view.GetPosition());
}

void EditorCamera::Awake() {
	auto go = gameObject.lock();

	instances.emplace_front(this);
	index = instances.begin();

	camera_sub += MouseModule::onMouseMove.Add(this, &EditorCamera::OnMouseMove);
	camera_sub += MouseModule::onMouseWheel.Add(this, &EditorCamera::OnMouseWheel);
	camera_sub += MouseModule::onMousePress.Add(this, &EditorCamera::OnMouseButton);
}

void EditorCamera::OnDestroy() {
	instances.erase(index);
}

void EditorCamera::SetHeight(float h) {
	view.SetHeight(h);
	GetGameObject()->transform->SetSize(view.GetSize());
}

void EditorCamera::SetScale(float s)
{
	if (s < 0.001f) s = 0.001f;
	if (s > 1000.f) s = 1000.f;
	view.SetScale(s);
}

std::shared_ptr<EditorCamera> EditorCamera::GetActiveCamera()
{
	return instances.empty() ? nullptr : instances.front()->GetSharedPtr<EditorCamera>();
}

View2D EditorCamera::GetView()
{
	return view;
}

void EditorCamera::GoToObject(std::shared_ptr<GameObject> obj)
{
	auto go = instances.front()->GetSharedPtr<EditorCamera>();
	if (!go) return;

	float newScale = 1;
	if (obj->transform->GetHeight() != 0) {
		newScale = std::clamp(go->view.GetHeight() / obj->transform->GetHeight() / 2, 0.01f, 10000.f);
	}
	go->view.SetScale(go->scale = newScale);
	
	go->GetGameObject()->transform->SetGlobalPosition(obj->transform->GetGlobalPosition());
}

void EditorCamera::Render()
{
	if (!GetActive()) return;

	renderTarget->Clear(bgColor);

	Vector2 size = view.GetSize();
	Vector2 pos = view.GetPosition();

	{
		Vector2 rsize = size / view.GetScale();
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

			draft.SetColor({ 0,0,0,0.5f });
			for (int i = 0; i <= count_x; i++)
			{
				draft.DrawLine({ start_x + real_cell_size * i, top }, { start_x + real_cell_size * i, bottom });
			}
			for (int i = 0; i <= count_y; i++)
			{
				draft.DrawLine({ left, start_y + real_cell_size * i }, { right, start_y + real_cell_size * i });
			}

			draft.SetColor({ 0.0f,0.0f,0.0f, (1.f - percent_lod) / 2.f });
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

	{
		EventController::CallAllComponents<GraphicComponent>(
			[this](std::shared_ptr<GraphicComponent> comp)
			{
				comp->GraphicUpdate();
				if (comp->va->Empty()) return;
				Draw(comp->va, comp->rs);
			});
	}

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
}

void EditorCamera::RenderAll()
{
	instances.front()->Render();
}


Vector2 EditorCamera::WorldToScreen(const Vector2& worldPos) const
{
	// Получаем матрицу вида-проекции (важен порядок умножения!)
	glm::mat4 viewProjMatrix = view.GetProjectionMatrix() * view.GetViewMatrix();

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

Vector2 EditorCamera::ScreenToWorld(const Vector2& screenPos) const
{
	Vector2 normalizedScreenPos = screenPos - imagePos - imageSize / 2;
	normalizedScreenPos.DivideTermWise(imageSize / 2);
	normalizedScreenPos.y *= -1;

	auto res = glm::inverse(view.GetProjectionMatrix() * view.GetViewMatrix()) * glm::vec4(normalizedScreenPos.x, normalizedScreenPos.y, 0, 1);

	return Vector2(res.x, res.y);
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
	Vector2 newPos = gameObject.lock()->transform->GetGlobalPosition();
	if (oldPos != newPos) {
		oldPos = newPos;
		view.SetPosition(newPos);
	}
	Vector2i newSize = renderTarget->GetSize();
	if (oldSize.x != newSize.x || oldSize.y != newSize.y) {
		oldSize = newSize;
		view.SetAspectRatio(float(newSize.x) / newSize.y);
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
		rs.shader->SetUniform("projview", view.GetProjectionMatrix() * view.GetViewMatrix());
		if(rs.shader->HasUniform("u_time"))
			rs.shader->SetUniform("u_time", totalTime.DeltaTimeForNow().count() / 1'000'000'000.f);
	}
	else
	{
		rs.material->Bind();
		rs.material->shader->SetUniform("model", glm::mat4(1));
		rs.material->shader->SetUniform("projview", view.GetProjectionMatrix() * view.GetViewMatrix());
	}

	rs.texture->Bind();

	va->Draw();

	renderTarget->BindAsRenderTarget(false);
}

void EditorCamera::DrawDraft(Draft const& draft)
{
	Vector2 newPos = gameObject.lock()->transform->GetGlobalPosition();
	if (oldPos != newPos) {
		oldPos = newPos;
		view.SetPosition(newPos);
	}
	Vector2i newSize = renderTarget->GetSize();
	if (oldSize.x != newSize.x || oldSize.y != newSize.y) {
		oldSize = newSize;
		view.SetAspectRatio(float(newSize.x) / newSize.y);
	}

	auto& defaultShader = RenderStates::GetDefaultShader();
	auto& defaultTexture = RenderStates::GetDefaultTexture();

	renderTarget->BindAsRenderTarget();
	defaultShader->Use();
	defaultShader->SetUniform("model", glm::mat4(1));
	defaultShader->SetUniform("projview", view.GetProjectionMatrix() * view.GetViewMatrix());

	for (auto& frame : draft.Iterate()) {
		if (frame.texture) {
			frame.texture->Bind();
		}
		else {
			defaultTexture->Bind();
		}
		frame.va->Draw();
	}
	renderTarget->BindAsRenderTarget(false);
}

void EditorCamera::SetterHeight(float h)
{
	view.SetHeight(h);
	GetGameObject()->transform->SetSize(view.GetSize());
}

float EditorCamera::GetterHeight()
{
	return view.GetHeight();
}

void EditorCamera::SetterRotation(float r)
{
	view.SetRotation(r);
}

float EditorCamera::GetterRotation()
{
	return view.GetRotation();
}

void EditorCamera::SetterScale(float s)
{
	view.SetScale(s);
}

float EditorCamera::GetterScale()
{
	return view.GetScale();
}