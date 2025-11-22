#include <Editor/Components/EditorCamera.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/MouseModule.hpp>
//#include <Engine/Graphics/Material.hpp>
#include <Engine/Core/Draft.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Editor/Components/Hierarchy.hpp>
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Events/KeyboardModule.hpp>
#include <Engine/Window/Time.hpp>
#include <Engine/Graphics/Shader.hpp>

#include <Engine/Core/ITransform.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Window/SubWindow.hpp>
#include <Engine/Events/Subscribe.hpp>

#include <Editor/Components/CommandHistory.hpp>
#include <Windows.h>
#include <numbers>

struct Camera {

};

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

void EditorCamera::OnGUI() 
{
	CameraBase::OnGUI();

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
			//db.Resize(winSize.x, winSize.y);

			view.SetHeight(winSize.y);
			view.SetAspectRatio(ptr->GetAspectRatio());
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
				ImGui::SetNextItemWidth(80);
				flightSpeed = std::clamp(flightSpeed, 0.5f, 1000.f);
				ImGui::InputFloat("##flightSpeed", &flightSpeed, 0.1f, 0.5f, "%.2f");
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
				ImGui::RadioButton("Rotate##GameWindow", &editorCamera_i, 1);
				ImGui::RadioButton("Frame##GameWindow", &editorCamera_i, 2);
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
				
				if (isOrbitCamera) {
					ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.0f, 0.6f, 0.0f, 1.0f)); // зелёный
					ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.0f, 0.8f, 0.0f, 1.0f));
					ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.0f, 1.0f, 0.0f, 1.0f));
				}
				else {
					ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.1f, 0.1f, 0.1f, 1.0f)); // тёмный
					ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
					ImGui::PushStyleColor(ImGuiCol_ButtonActive, ImVec4(0.3f, 0.3f, 0.3f, 1.0f));
				}

				// сама кнопка
				if (ImGui::Button("Orbit")) {
					isOrbitCamera = !isOrbitCamera; // переключаем режим
				}

				// вернуть цвета
				ImGui::PopStyleColor(3);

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
			}
		}
	}
	ImGui::End();
}

std::list<std::pair<Vector3, Vector3>> captured_ray_trace;


EditorCamera::EditorCamera() //:renderTarget(RenderTexture::Create())
{
}

void EditorCamera::Awake() {
	CameraBase::Awake();
	//auto go = gameObject.lock();

	objectTransformer.cam = GetSharedPtr<EditorCamera>();

	camera_sub += MouseModule::onMouseMove.Add(this, &EditorCamera::OnMouseMove);
	camera_sub += MouseModule::onMouseWheel.Add(this, &EditorCamera::OnMouseWheel);
	camera_sub += MouseModule::onMousePress.Add(this, &EditorCamera::OnMouseButton);
	camera_sub += KeyboardModule::onAnyKeysPress.Add(this, &EditorCamera::OnKeyboardKeyPress);
	camera_sub += DualSenseManager::onStick.Add(this, &EditorCamera::OnControllerStick);
	camera_sub += DualSenseManager::onTrigger.Add(this, &EditorCamera::OnControllerTrigger);
	//camera_sub += KeyboardModule::onKeyRelease.Add(this, &EditorCamera::OnKeyboardKeyClick);
}

void EditorCamera::Update()
{
	CameraBase::Update();
	//if (target.expired()) return;
	//
	//GetGameObject()->transform->SetGlobalPosition(target.lock()->transform->GetGlobalPosition());

	//Draft::SetColor(RGBA::Green);
	//Draft::DrawLine(0, view3d.GetPosition());

	for(auto& [cam_pos, ray_dir] : captured_ray_trace)
	{
		Draft::SetColor(RGBA::Red);
		Draft::DrawLine(cam_pos, cam_pos + ray_dir * 10000);
	}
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

	glm::vec4 ray_eye = glm::inverse(view.GetProjectionMatrix()) * ray_clip;
	ray_eye = glm::vec4(ray_eye.x, ray_eye.y, 1.0f, 0.0f); // направление (w = 0)

	glm::vec3 ray_world = glm::normalize(glm::vec3(glm::inverse(view.GetViewMatrix()) * ray_eye));

	//captured_ray_trace.push_back({ view3d.GetPosition(), Vector3(ray_world.x, ray_world.y, ray_world.z) });

	return Vector3(ray_world.x, ray_world.y, ray_world.z);
}


void ObjectTransformer::OnClickOnViewport(MouseData md)
{
	if (axes_selected & 0b1) return;

	auto lock = cam.lock();
	auto viewType = lock->view.GetType();
	auto viewDim = lock->view.GetDimension();

	if (!Hierarchy::selectedObject.expired())
	{
		if(viewDim == View::Dimension::_3D)
		{
		
			auto& transform = Hierarchy::selectedObject.lock()->transform;
			const Vector3 obj_center = transform->GetGlobalPosition3D();

			const Vector3 ray_dir = lock->TranslateUIPoint2WorldVector(md.windowPosition);
			const Vector3 cam_center = lock->view.GetPosition();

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

	if (viewDim == View::Dimension::_3D)
	{
		const Vector3 ray_world = lock->TranslateUIPoint2WorldVector(md.windowPosition);

		const Vector3 cam_pos = lock->view.GetPosition();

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
	if (Hierarchy::selectedObject.expired()) return;
	if (!viewport_contains_pointer && !(axes_selected & 0b1)) return;
	auto lock = cam.lock();
	int transform_type = lock->editorCamera_i;
	auto viewDim = lock->view.GetDimension();

	if (viewDim == View::Dimension::_2D) {
		if (transform_type == 0) // move
		{
			std::shared_ptr<GameObject> obj = Hierarchy::selectedObject.lock();
			auto& transform = obj->transform;
			
			const Vector2 point = lock->ScreenToWorld(md.windowPosition);
			const Vector2 obj_center = transform->GetGlobalPosition();
			//Vector3 obj_rot = transform->GetRotation3D();
			//const Vector2 cam_center = lock->view2d.GetPosition();

			float length = 20.f / lock->view.GetScale();
			const float axis_length = this->axis_length * axis_camera_scale * length;
			const float axis_width_2 = this->axis_width_2 * axis_camera_scale * length;


			Rect rect_xy({ obj_center.x - axis_width_2, obj_center.y - axis_width_2 },	{ obj_center.x + axis_width_2, obj_center.y + axis_width_2 });
			Rect rect_x ({ obj_center.x + axis_width_2, obj_center.y - axis_width_2 },	{ obj_center.x + axis_length, obj_center.y + axis_width_2 });
			Rect rect_y ({ obj_center.x - axis_width_2, obj_center.y + axis_width_2 },	{ obj_center.x + axis_width_2, obj_center.y + axis_length });

			if (!(axes_selected & 0b1) && md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Press)
			{
				obj_start_pos = transform->GetPosition3D();

				if (rect_xy.Contains(point)) {
					axes_selected = Axis::X | Axis::Y;
					plane_normal = Vector3(0, 0, 1);
					plane_pos = obj_center;
					grab_compensation = obj_center - point;
				}
				else if (rect_x.Contains(point)) {
					axes_selected = Axis::O | Axis::X;
					plane_normal = Vector3(0, 0, 1);
					plane_pos = obj_center;
					grab_compensation = obj_center - point;
				}
				else if (rect_y.Contains(point)) {
					axes_selected = Axis::O | Axis::Y;
					plane_normal = Vector3(0, 0, 1);
					plane_pos = obj_center;
					grab_compensation = obj_center - point;
				}
			}

			if (md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Release)
			{
				if (axes_selected & 0b1) {
					CommandHistory::ExecuteCommand(std::make_unique<MoveObject2DCommand>(obj->GetUUID(), Vector2(obj_start_pos), obj->transform->GetPosition()));
				}
				axes_selected = Axis::O | Axis::O;
			}

			if (md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Press)
			{
				Vector2 res = point;
				res += grab_compensation;
				res.Round(1);

				switch (axes_selected)
				{
				case 0b0111:
					transform->SetGlobalPosition((Vector2)res);
					break;
				case 0b0011:
					transform->SetGlobalX(res.x);
					break;
				case 0b0101:
					transform->SetGlobalY(res.y);
					break;
				}
			}
		}
		else if (transform_type == 1) // rotate
		{
			std::shared_ptr<GameObject> obj = Hierarchy::selectedObject.lock();
			auto& transform = obj->transform;

			const Vector2 point = lock->ScreenToWorld(md.windowPosition);
			const Vector2 obj_center = transform->GetGlobalPosition();
			Vector2 relative_point = point - obj_center;
			//Vector3 obj_rot = transform->GetRotation3D();
			//const Vector2 cam_center = lock->view2d.GetPosition();

			float length = 20.f / lock->view.GetScale();
			const float axis_length = this->axis_length * axis_camera_scale * length;
			const float axis_width_2 = this->axis_width_2 * axis_camera_scale * length;

			float outer_radius = axis_length;
			float inner_radius = axis_length - axis_width_2;

			if (!(axes_selected & 0b1) && md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Press)
			{
				obj_start_rotation = transform->GetRotation();

				float length_sqr = relative_point.LengthSquared();

				if (inner_radius * inner_radius <= length_sqr && length_sqr <= outer_radius * outer_radius)
				{
					axes_selected = Axis::O | Axis::Z;
					plane_normal = Vector3(0, 0, 1);
					plane_pos = obj_center;
				}
			}

			if (md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Release)
			{
				if (axes_selected & 0b1) {
					//CommandHistory::ExecuteCommand(std::make_unique<MoveObject2DCommand>(obj->GetUUID(), Vector2(obj_start_pos), obj->transform->GetPosition()));
				}
				axes_selected = Axis::O | Axis::O;
			}

			if (md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Press)
			{
				float angle = atan2(-relative_point.y, -relative_point.x) + std::numbers::pi_v<float>;
				//res += grab_compensation;
				//res.Round(1);

				switch (axes_selected)
				{
				case 0b1001: // Z
					transform->SetRotation(angle);
					break;
				}
			}
		}
		else // rect edit
		{

		}
		//if (md.keys[(int)MouseData::MouseButton::Left] == MouseData::ButtonState::Press) {
		//	go->transform->Move(ScreenToWorld(0) - ScreenToWorld(md.delta));
		//	cameraGrabbed = true;
		//}
		//else if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Release) {
		//	cameraGrabbed = false;
		//}
	}
	else {
		if (transform_type == 0) // move
		{
			std::shared_ptr<GameObject> obj = Hierarchy::selectedObject.lock();
			auto& transform = obj->transform;

			const Vector3 ray_dir = lock->TranslateUIPoint2WorldVector(md.windowPosition);
			const Vector3 obj_center = transform->GetGlobalPosition3D();
			//Vector3 obj_rot = transform->GetRotation3D();
			const Vector3 cam_center = lock->view.GetPosition();

			float length = sqrtf((cam_center - obj_center).Length());
			const float axis_length = this->axis_length * axis_camera_scale * length;
			const float axis_width_2 = this->axis_width_2 * axis_camera_scale * length;


			Cube cube_xyz({ obj_center.x - axis_width_2, obj_center.y - axis_width_2, obj_center.z - axis_width_2 }, { obj_center.x + axis_width_2, obj_center.y + axis_width_2, obj_center.z + axis_width_2 });
			Cube cube_x  ({ obj_center.x + axis_width_2, obj_center.y - axis_width_2, obj_center.z - axis_width_2 }, { obj_center.x + axis_length, obj_center.y + axis_width_2, obj_center.z + axis_width_2 });
			Cube cube_y  ({ obj_center.x - axis_width_2, obj_center.y + axis_width_2, obj_center.z - axis_width_2 }, { obj_center.x + axis_width_2, obj_center.y + axis_length, obj_center.z + axis_width_2 });
			Cube cube_z  ({ obj_center.x - axis_width_2, obj_center.y - axis_width_2, obj_center.z + axis_width_2 }, { obj_center.x + axis_width_2, obj_center.y + axis_width_2, obj_center.z + axis_length });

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
		else if (transform_type == 1) // rotate
		{

		}
		else // rect edit
		{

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

HCURSOR CreateInvisibleCursor()
{
	// Маски курсора (полностью прозрачные)
	BYTE ANDmaskCursor[32] = { 0 };
	BYTE XORmaskCursor[32] = { 0 };

	return CreateCursor(
		nullptr,   // дескриптор экземпляра приложения
		0, 0,        // точка "горячей зоны" (x,y)
		0, 0,      // ширина и высота курсора
		ANDmaskCursor,
		XORmaskCursor
	);
}

void EditorCamera::OnMouseMove(MouseData md)
{
	if (!is_active_window) return;
	if (!GetActive()) return;
	auto go = GetGameObject();
	if (!go) return;

	static auto empty_cursor = CreateInvisibleCursor();
	static Vector2 mPos;
	static bool isGrabbed{ false };
	Vector2 delta = 0.f;
	auto viewDim = view.GetDimension();

	bool contains{ md.windowPosition.AllMoreEqThan(imagePos) && md.windowPosition.AllLessEqThan(imagePos + imageSize) };

	if (cameraGrabbed || !cameraGrabbed && contains)
	{
		if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Press)
		{
			SetCursor(empty_cursor);
			if (!isGrabbed) {
				isGrabbed = true;
				mPos = MouseModule::GetMouseWindowPos();
			}
			delta = MouseModule::GetMouseWindowPos() - mPos;
			MouseModule::SetMouseWindowPos(mPos);
		}
		else
		{
			isGrabbed = false;
			SetCursor(LoadCursor(NULL, IDC_ARROW));
		}
		if (viewDim == View::Dimension::_2D) // 2D
		{
			if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Press) {
				Vector2 move_delta = ScreenToWorld(0) - ScreenToWorld(delta);
				//go->transform->Move();
				view.Move(move_delta);
			}
			else if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Release) {
				cameraGrabbed = false;
			}
		}
		else // 3D 
		{
			if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Press) {
					//Vector2 rot = delta / 450.f;
					constexpr float degree2radians = 3.1415926f / 180.f;
					constexpr float pixel2degree = 1.f / 30.f;
					Vector2 rot = delta * pixel2degree * degree2radians;
					view.AddRotation(Vector3(rot.y, rot.x, 0));

					if (isOrbitCamera && !Hierarchy::selectedObject.expired())
					{
						static Vector3 target;

						if (!cameraGrabbed) {
							target = Hierarchy::selectedObject.lock()->transform->GetGlobalPosition3D();
						}
						const float distance = (view.GetPosition() - target).Length();

						glm::vec4 ray_clip(0, 0, -1.0f, 1.0f);

						glm::vec4 ray_eye = glm::inverse(view.GetProjectionMatrix()) * ray_clip;
						ray_eye = glm::vec4(ray_eye.x, ray_eye.y, 1.0f, 0.0f); // направление (w = 0)

						glm::vec3 ray_world = glm::normalize(glm::vec3(glm::inverse(view.GetViewMatrix()) * ray_eye));

						Vector3 ray{ ray_world.x, ray_world.y, ray_world.z };

						view.SetPosition(target - ray * distance);
					}
			}
			else if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Release) {
				cameraGrabbed = false;
			}
		}
		if (md.keys[(int)MouseData::MouseButton::Right] == MouseData::ButtonState::Press)
		{
			cameraGrabbed = true;
		}
	}

	objectTransformer.OnMoveMouse(md, contains);
}

void EditorCamera::OnControllerStick(DualSenseManager::StickData sd)
{
	if (sd.side == sd.Right) {
		Vector2 rot = Vector2(sd.x, sd.y) / 20.f;
		view.AddRotation(Vector3(-rot.y, -rot.x, 0));

		if (isOrbitCamera && !Hierarchy::selectedObject.expired())
		{
			static Vector3 target;

			if (!cameraGrabbed) {
				target = Hierarchy::selectedObject.lock()->transform->GetGlobalPosition3D();
			}
			const float distance = (view.GetPosition() - target).Length();

			glm::vec4 ray_clip(0, 0, -1.0f, 1.0f);

			glm::vec4 ray_eye = glm::inverse(view.GetProjectionMatrix()) * ray_clip;
			ray_eye = glm::vec4(ray_eye.x, ray_eye.y, -1.0f, 0.0f); // направление (w = 0)

			glm::vec3 ray_world = glm::normalize(glm::vec3(glm::inverse(view.GetViewMatrix()) * ray_eye));

			Vector3 ray{ ray_world.x, ray_world.y, ray_world.z };

			view.SetPosition(target - ray * distance);
		}
	}
	else {
		const float _speed = updateTime.DeltaTimeSeconds() * flightSpeed;
		
		if (isOrbitCamera && !Hierarchy::selectedObject.expired())
		{
			view.Move(Vector3(0, 0, sd.y * _speed * 100));
		}
		else 
		{
			view.Move(Vector3(-sd.x * _speed * 100.0f, 0, sd.y * _speed * 100.0f));
		}
	}
}

void EditorCamera::OnControllerTrigger(DualSenseManager::TriggerData td)
{
	const float _speed = updateTime.DeltaTimeSeconds() * flightSpeed;

	if (isOrbitCamera && !Hierarchy::selectedObject.expired()) {}
	else
	{
		view.Move(Vector3(0, td.x * (td.side == td.Left ? -1 : 1) * _speed * 100.0f, 0));
	}
}



void EditorCamera::OnMouseWheel(MouseData md)
{
	if (!is_active_window) return;
	if (!GetActive()) return;
	//auto go = GetGameObject();
	auto viewDim = view.GetDimension();

	if (viewDim == View::Dimension::_2D) {
		bool contains{ md.windowPosition.AllMoreEqThan(imagePos) && md.windowPosition.AllLessEqThan(imagePos + imageSize) };
		if (!contains) return;

		if (KeyboardModule::IsKeyPressed(Keyboard::Key::Alt))
		{
			float delta{ KeyboardModule::IsKeyPressed(Keyboard::Key::Control) ? 0.02f : 0.08f };
			if (md.wheel.y < 0) delta *= -1;

			static float rotZ{ 0 };
			rotZ += delta;

			view.SetRotationZ(rotZ);
		}
		else 
		{
			float delta{ KeyboardModule::IsKeyPressed(Keyboard::Key::Control) ? 0.02f : 0.08f };
			if (md.wheel.y < 0) delta *= -1;

			float newScale = view.GetScale() * (1 + delta);

			if (newScale < 0.001f) newScale = 0.001f;
			if (newScale > 1000.f) newScale = 1000.f;

			view.ZoomToPoint(newScale, -NormalizePointOnScreen(md.windowPosition));
			//go->transform->SetGlobalPosition(view.GetPosition2D());
		}
	}
	else 
	{
		if (cameraGrabbed) {
			flightSpeed += std::signbit(md.wheel.y) ? -0.5 : 0.5;
			if (flightSpeed < 0.5) flightSpeed = 0.5f;
		}
	}
}

void EditorCamera::OnKeyboardKeyPress(KeysData md)
{
	if (!is_active_window) return;
	if (!GetActive()) return;

	if (md.keys.contains(Keyboard::Key::Control)) return;

	auto viewDim = view.GetDimension();
	if (viewDim == View::Dimension::_3D)
	{
		const float _speed = updateTime.DeltaTimeSeconds() * flightSpeed;

		Vector3 pos;

		if (isOrbitCamera && !Hierarchy::selectedObject.expired())
		{
			pos =
			{
				0,
				0,
				(float)md.keys.contains(Keyboard::Key::W) - (float)md.keys.contains(Keyboard::Key::S)
			};
		}
		else
		{
			pos =
			{
				(float)md.keys.contains(Keyboard::Key::D) - (float)md.keys.contains(Keyboard::Key::A),
				(float)md.keys.contains(Keyboard::Key::E) - (float)md.keys.contains(Keyboard::Key::Q),
				(float)md.keys.contains(Keyboard::Key::W) - (float)md.keys.contains(Keyboard::Key::S)
			};
		}

		pos.SetNormalize();

		pos *= _speed * 100; // перевод м/с в мм/с 

		if(pos.x || pos.y || pos.z) view.MoveForward(pos);
	}
}

void EditorCamera::OnKeyboardKeyClick(KeyData md)
{
	//if (md.code == Keyboard::Key::Control) {
	//	isOrbitCamera = !isOrbitCamera;
	//}
}



void EditorCamera::OnDestroy() {
	CameraBase::OnDestroy();
}

void EditorCamera::SetHeight(float h) {
	//if (viewIs2d) {
		view.SetHeight(h);
		//GetGameObject()->transform->SetSize(view.GetSize());
	//}
}

void EditorCamera::SetScale(float s)
{
	if (s < 0.001f) s = 0.001f;
	if (s > 1000.f) s = 1000.f;
	view.SetScale(s);
}

//std::shared_ptr<EditorCamera> EditorCamera::GetActiveCamera()
//{
//	return instances.empty() ? nullptr : instances.front()->GetSharedPtr<EditorCamera>();
//}

View EditorCamera::GetView() const
{
	return view;
}

void EditorCamera::GoToObject(std::shared_ptr<GameObject> obj)
{
	//auto go = instances.front()->GetSharedPtr<EditorCamera>();
	//if (!go) return;

	auto viewDim = view.GetDimension();
	if (viewDim == View::Dimension::_2D)
	{
		float newScale = 1;
		if (obj->transform->GetHeight() != 0) {
			newScale = std::clamp(view.GetHeight() / obj->transform->GetHeight() / 2, 0.01f, 10000.f);
		}
		view.SetScale(newScale);
		//GetGameObject()->transform->SetGlobalPosition(obj->transform->GetGlobalPosition());
	}
	else
	{
		// центр объекта
		Vector3 objPos = obj->transform->GetGlobalPosition3D();
		Vector3 objSize = obj->transform->GetSize3D();
		float objHalfHeight = objSize.y * 0.5f;

		// параметры камеры
		glm::mat4 viewM = view.GetViewMatrix();
		glm::mat4 projM = view.GetProjectionMatrix();

		// извлекаем FOV из проекционной матрицы (для перспективы)
		float fov = 2.0f * atan(1.0f / projM[1][1]); // proj[1][1] = 1/tan(fov/2)

		// расстояние до объекта
		float distance = objHalfHeight / tan(fov * 0.25f);

		// направление камеры (forward в мировых координатах)
		glm::vec3 _forward = glm::normalize(glm::vec3(viewM[0][2], viewM[1][2], viewM[2][2]));
		Vector3 forward{ _forward.x, _forward.y, _forward.z };
		// новая позиция камеры
		Vector3 newCamPos = objPos - forward * distance;

		// телепортируем камеру (только позицию!)
		view.SetPosition(newCamPos);
	}

}

//void EditorCamera::SetBgColor(RGBA col)
//{
//	bgColor = col;
//}
//
//void EditorCamera::SetDepth(int16_t d)
//{
//	depth = d;
//}

void EditorCamera::TurnOnOrthographic()
{
	view.SetType(View::Type::Orthographic);
}

void EditorCamera::TurnOnPerspective()
{
	view.SetType(View::Type::Perspective);
}

void EditorCamera::TurnOn2d()
{
	view.SetDimension(View::Dimension::_2D);
	//viewIs2d = true;
}

void EditorCamera::TurnOn3d()
{
	view.SetDimension(View::Dimension::_3D);
	//viewIs2d = false;
}

//void EditorCamera::SetGridVisible(bool _b)
//{
//	gridVisible = _b;
//}

struct RenderItemCompare {
	bool operator()(const std::shared_ptr<GameObject>& a, const std::shared_ptr<GameObject>& b) const noexcept 
	{
		if (a->materialType != b->materialType)
			return a->materialType < b->materialType;
		
		if (a->materialType == Material::Transparent) {
			return a->distanceToCamera > b->distanceToCamera;
		}
		else {
			return a->distanceToCamera < b->distanceToCamera;
		}

		//return false;
	}
};

void SetOpenGLRenderSettings(Material::Type type) {
	auto& settings = Material::GetMaterial(type);
	
	// Depth test
	if (settings->depthTest)
		glEnable(GL_DEPTH_TEST);
	else
		glDisable(GL_DEPTH_TEST);
	
	// Depth write
	glDepthMask(settings->depthWrite ? GL_TRUE : GL_FALSE);

	// Depth function
	switch (settings->depthFunc) {
	case DepthFunc::Less:         glDepthFunc(GL_LESS); break;
	case DepthFunc::LessEqual:    glDepthFunc(GL_LEQUAL); break;
	case DepthFunc::Equal:        glDepthFunc(GL_EQUAL); break;
	case DepthFunc::Gequal:       glDepthFunc(GL_GEQUAL); break;
	case DepthFunc::Greater:      glDepthFunc(GL_GREATER); break;
	case DepthFunc::Always:       glDepthFunc(GL_ALWAYS); break;
	case DepthFunc::Never:        glDepthFunc(GL_NEVER); break;
	default:                      glDepthFunc(GL_LESS); break;
	}
	
	// Face culling
	if (settings->cullMode != CullMode::None)
		glEnable(GL_CULL_FACE);
	else
		glDisable(GL_CULL_FACE);

	switch (settings->cullMode) {
	case CullMode::Back:    glCullFace(GL_BACK); break;
	case CullMode::Front:   glCullFace(GL_FRONT); break;
	case CullMode::FrontAndBack: glCullFace(GL_FRONT_AND_BACK); break;
	case CullMode::None: break;
	}

	//glFrontFace(GL_CCW);               // Вершины против часовой = фронт

	// Blending
	if (settings->blendMode != BlendMode::None)
		glEnable(GL_BLEND);
	else
		glDisable(GL_BLEND);

	switch (settings->blendMode) {
	case BlendMode::Alpha:
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		break;
	case BlendMode::Add:
		glBlendFunc(GL_ONE, GL_ONE);
		break;
	case BlendMode::Mult:
		glBlendFunc(GL_DST_COLOR, GL_ZERO);
		break;
	case BlendMode::Premultiplied:
		glBlendFunc(GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
		break;
	case BlendMode::None:
		break;
	}

	//glEnable(GL_BLEND);
	//glBlendEquationSeparate(GL_FUNC_ADD, GL_FUNC_ADD); // Уравнения смешивания для RGB и Alpha
	//glBlendFuncSeparate(
	//	GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, // RGB компоненты
	//	GL_ONE, GL_ONE                        // Alpha компонент (если нужно отдельное управление)
	//);
	
}



void EditorCamera::Render()
{
	//CameraBase::Render();

	if (!GetActive()) return;

	renderTarget->Clear(bgColor);

	//glEnable(GL_DEPTH_TEST);
	
	std::shared_ptr<GameObject> selectedObject = Hierarchy::selectedObject.expired() ? nullptr : Hierarchy::selectedObject.lock();
	auto viewDim = view.GetDimension();

	//{
	//	if (viewIs2d) {
	//		Vector2 newPos = gameObject.lock()->transform->GetGlobalPosition();
	//		if (oldPos != newPos) {
	//			oldPos = newPos;
	//			view2d.SetPosition(newPos);
	//		}
	//		Vector2i newSize = renderTarget->GetSize();
	//		if (oldSize.x != newSize.x || oldSize.y != newSize.y) {
	//			oldSize = newSize;
	//			view2d.SetAspectRatio(float(newSize.x) / newSize.y);
	//		}
	//	}
	//	else {
	//	}
	//}

	/*
	
	* Функция Draw()
	   название	   |  Depth test  |  Depth write  |    Blend	|	DepthFunc  |
	Opaque		   |	on		  |		on		  |		off		|	 LEQUAL	   |
	AlphaTested	   |	on		  |		on		  |		off		|	 LEQUAL	   |
	Skybox		   |	on		  |		off		  |		off		|	 LEQUAL	   |
	Transparent	   |	on		  |		off		  |		BLEND	|	 LEQUAL	   |
	Additive	   |	on		  |		off		  |		ADD		|	 LEQUAL	   |
	Volumetric	   |	on		  |		off		  |		BLEND	|	 LEQUAL	   |

	* Функция Draft()
	Draft   	   | Blend mode: BLEND
	
	* Функция PostProcessing()
	PostProcessing | Экранные шейдеры
	
	* Функция GUI()
	UI			   | Blend mode: BLEND

	*/


	std::set<std::shared_ptr<GameObject>, RenderItemCompare> renderQueue;

	float d = 0;
	Vector3 cam_pos = view.GetPosition();

	{
		EventController::CallAllGameObjects(
			[&](std::shared_ptr<GameObject> go)
			{
				if (!go->GetActive()) return;

				if (go->materialType == Material::Transparent) {
					//if (viewIs2d) {
						//go->distanceToCamera =  go->transform->GetGlobalZ();
					//}
					//else {
						go->distanceToCamera = (go->transform->GetGlobalPosition3D() - cam_pos).LengthSquared();
					//}
				}
				else {
					go->distanceToCamera = d;
					d += 1.f;
				}
				renderQueue.insert(go);
			}
		);
	}

	Material::Type currentType = Material::Type::None;

	for (auto& go : renderQueue)
	{
		if (currentType != go->materialType) 
		{
			// смена типа
			currentType = go->materialType;
			// настройки
			SetOpenGLRenderSettings(currentType);
		}
	
		for (auto& [hash, comp] : go->GetComponentsRef())
		{
			const std::shared_ptr<GraphicComponent>& gc = std::dynamic_pointer_cast<GraphicComponent>(comp);
			if (!gc) continue;
			gc->GraphicAdvancedUpdate();
			Draw(gc->vaa, gc->rs);
		}
	}

	//{
	//	EventController::CallAllComponentsAndGO<GraphicComponent>(
	//		[this, selectedObject](std::shared_ptr<GameObject> go, std::shared_ptr<GraphicComponent> comp)
	//		{
	//			comp->GraphicAdvancedUpdate();
	//			Draw(comp->vaa, comp->rs);
	//		});
	//}
	//SetOpenGLRenderSettings(Material::Type::None);
	//db.Update((GLuint)renderTarget->GetFBO());
	//db.Draw(renderTarget);

	SetOpenGLRenderSettings(Material::Draft);
	DrawDraft();

	if (gridVisible)
	{
		//Draft::InitFrameMap();
		if (viewDim == View::Dimension::_2D)
		{
			Vector2 size = view.GetSize();
			Vector2 pos = view.GetPosition2D();
			Vector2 rsize = size / view.GetScale();
			
			//Draft::SetColor(bgColor);
			//Draft::DrawRect({ pos.x, pos.y, 99999 }, { rsize.x + 1, rsize.y + 1 });
	
			float
				left = pos.x - rsize.x / 2,
				right = pos.x + rsize.x / 2,
				top = pos.y + rsize.y / 2,
				bottom = pos.y - rsize.y / 2;
	
			float max_size = std::max(rsize.x, rsize.y);
	
			int min_size = 25;
			float k = int(max_size / min_size / 10); // псевдо квадратичный уровень детализации
			if (!k) k = 1;
			// k = (1,2,3,...,inf)
	
			int lod = 1 + int(log2f(k)); // уровень детализации
			float percent_lod = log2f(max_size / min_size / 10.f) - int(log2f(k));
			percent_lod = std::clamp(percent_lod, 0.f, 1.f);
	
			// lod = (1,2,3,...,inf)
	
			// Basic
			int real_cell_size = (int)powf(2, lod) * min_size;
			int64_t cnt = int64_t(max_size / real_cell_size / 2) + 1;
			Vector2 pos_ = Vector2(roundf(pos.x / real_cell_size), roundf(pos.y / real_cell_size)) * real_cell_size;
			int not_x_i{ -int(pos_.x) / real_cell_size }, not_y_i{ -int(pos_.y) / real_cell_size };
			//pos_ += 50;
	
			Draft::SetColor({ 1.0f, 1.0f, 1.0f, 0.3f });
			for (int64_t i = -cnt-1; i <= cnt; i++)
			{
				if (i == not_x_i) continue;
				Draft::DrawLine({ pos_.x + real_cell_size * i, bottom - 50 }, { pos_.x + real_cell_size * i, top });
			}
			for (int64_t i = -cnt-1; i <= cnt; i++)
			{
				if (i == not_y_i) continue;
				Draft::DrawLine({ left - 50, pos_.y + real_cell_size * i }, { right, pos_.y + real_cell_size * i });
			}
	
			pos_ += real_cell_size / 2;
			Draft::SetColor({ 1.0f, 1.0f, 1.0f, (1.f - percent_lod) / 5.f });
			for (int64_t i = -cnt-1; i < cnt; i++)
			{
				Draft::DrawLine({ pos_.x + real_cell_size * i, bottom - 50}, { pos_.x + real_cell_size * i, top });
			}
			for (int64_t i = -cnt-1; i < cnt; i++)
			{
				Draft::DrawLine({ left - 50, pos_.y + real_cell_size * i }, { right, pos_.y + real_cell_size * i });
			}
	
			Draft::SetColor({ 1.0f, 0.0f, 0.0f, 0.5f }); // x
			Draft::DrawLine({ left-50, 0 }, { right, 0 });
			
			Draft::SetColor({ 0.0f, 1.0f, 0.0f, 0.5f }); // y
			Draft::DrawLine({ 0, top }, { 0, bottom-50 });
		}
		else 
		{
			Vector3 pos = view.GetPosition();
			float dist = abs(pos.y) * 5;
			constexpr float max_height = 100000.f;
			if (dist < max_height)
			{
				float alpha = pow(1.f - dist / max_height, 2.f);
				int min_size = 100;
				float k = int(dist / min_size / 10); // псевдо квадратичный уровень детализации
				if (!k) k = 1; // k = (1,2,3,...,inf)

				int lod = 1 + int(log2f(k)); // уровень детализации
				float percent_lod = log2f(dist / min_size / 10.f) - int(log2f(k));

				int64_t cnt = 30; // *2
				int real_cell_size = (int)powf(2, lod) * min_size;
				float max_dist = cnt * real_cell_size;
				Vector2 pos_ = Vector2(int(pos.x / real_cell_size), int(pos.z / real_cell_size)) * real_cell_size;
				int not_x_i{ -int(pos_.x) / real_cell_size }, not_y_i{ -int(pos_.y) / real_cell_size };
				//pos_.x += 50;

				Draft::SetColor({ 1.0f, 1.0f, 1.0f, 0.3f * alpha });
				for (int64_t i = -cnt; i <= cnt; i++)
				{
					if (i == not_x_i) continue;
					Draft::DrawLine({ pos_.x + real_cell_size * i, 0,  pos.z + max_dist }, { pos_.x + real_cell_size * i, 0, pos.z - max_dist });
				}
				for (int64_t i = -cnt; i <= cnt; i++)
				{
					if (i == not_y_i) continue;
					Draft::DrawLine({ pos.x + max_dist, 0, pos_.y + real_cell_size * i }, { pos.x - max_dist, 0, pos_.y + real_cell_size * i });
				}

				pos_ += real_cell_size / 2;

				Draft::SetColor({ 1.0f, 1.0f, 1.0f, (1.f - std::clamp(percent_lod, 0.f, 1.f)) / 5.f * alpha });
				for (int64_t i = -cnt; i < cnt; i++)
				{
					Draft::DrawLine({ pos_.x + real_cell_size * i, 0,  pos.z + max_dist }, { pos_.x + real_cell_size * i, 0, pos.z - max_dist });
				}
				for (int64_t i = -cnt; i < cnt; i++)
				{
					Draft::DrawLine({ pos.x + max_dist, 0, pos_.y + real_cell_size * i }, { pos.x - max_dist, 0, pos_.y + real_cell_size * i });
				}

				Draft::SetColor({ 1.0f, 0.0f, 0.0f, 0.5f * alpha }); // x
				Draft::DrawLine({ pos.x + max_dist, 0, 0 }, { pos.x - max_dist, 0, 0 });

				Draft::SetColor({ 0.0f, 0.0f, 1.0f, 0.5f * alpha }); // z
				Draft::DrawLine({ 0, 0,  pos.z + max_dist }, { 0, 0, pos.z - max_dist });
			}
		}
		DrawDraft();
	}
	
	
	{
		//Draft::InitFrameMap();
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
		DrawDraft();
	}
	
	glDisable(GL_DEPTH_TEST);
	DrawControls();
	glEnable(GL_DEPTH_TEST);
	
	SetOpenGLRenderSettings(Material::UI);
}

//void EditorCamera::RenderAll()
//{
//	instances.front()->Render();
//}


Vector2 EditorCamera::WorldToScreen(const Vector2& worldPos) const
{
	glm::mat4 viewProjMatrix;

	viewProjMatrix = view.GetProjectionMatrix() * view.GetViewMatrix();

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

	viewProjMatrix = view.GetProjectionMatrix() * view.GetViewMatrix();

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
	glm::highp_vec4 res = glm::inverse(view.GetProjectionMatrix() * view.GetViewMatrix()) * glm::vec4(normalizedScreenPos.x, normalizedScreenPos.y, 0, 1);
	
	return Vector2(res.x, res.y);
}

Vector3 EditorCamera::ScreenToWorld3D(const Vector2& screenPos) const
{
	Vector2 normalizedScreenPos = screenPos - imagePos - imageSize / 2;
	normalizedScreenPos.DivideTermWise(imageSize / 2);
	normalizedScreenPos.y *= -1;
	glm::highp_vec4 res  = glm::inverse(view.GetProjectionMatrix() * view.GetViewMatrix()) * glm::vec4(normalizedScreenPos.x, normalizedScreenPos.y, 0, 1);

	return Vector3(res.x, res.y, res.z);
}

Vector2 EditorCamera::NormalizePointOnScreen(const Vector2& screenPos) const
{
	Vector2 normalizedScreenPos = screenPos - imagePos - imageSize / 2;
	normalizedScreenPos.DivideTermWise(imageSize / 2);
	normalizedScreenPos.y *= -1;

	return normalizedScreenPos;
}

void EditorCamera::Draw(std::shared_ptr<VertexAdvanced> const& va, RenderStates rs)
{
	if (va->Empty()) return;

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

	//if (!rs.material)
	//{

	rs.shader->Use();
	rs.shader->SetUniform("u_model", transform);
	rs.shader->SetUniform("u_projview", view.GetProjectionMatrix() * view.GetViewMatrix());
	rs.shader->SetUniform("u_proj", view.GetProjectionMatrix());
	rs.shader->SetUniform("u_view", view.GetViewMatrix());
	rs.shader->SetUniform("u_cameraPos", view.GetGlmPosition());

	//}
	//else
	//{
	//	rs.material->Bind();
	//	rs.material->shader->SetUniform("u_model", transform);
	//	if (viewIs2d) {
	//		rs.material->shader->SetUniform("u_projview", view2d.GetProjectionMatrix() * view2d.GetViewMatrix());
	//	}
	//	else {
	//		rs.material->shader->SetUniform("u_projview", view3d.GetProjectionMatrix() * view3d.GetViewMatrix());
	//		rs.shader->SetUniform("u_cameraPos", view3d.GetGlmPosition());
	//	}
	//}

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
	auto& defaultTexture = RenderStates::GetDefaultTexture();

	renderTarget->BindAsRenderTarget();

	glm::mat4 view_mat = view.GetProjectionMatrix() * view.GetViewMatrix();
	auto viewDim = view.GetDimension();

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
		if (frame.lookAtCamera && viewDim == View::Dimension::_3D) transform *= glm::mat4_cast(view.GetGlmQuaternion());

		std::shared_ptr<Shader> shader;
		if (frame.vaa->HasFormat(VertexFormat::Position2D)) {
			shader = RenderStates::GetDefaultShader();
		}
		else {
			shader = RenderStates::GetDefaultShader3D();
		}

		shader->Use();
		shader->SetUniform("u_model", transform);
		shader->SetUniform("u_projview", view_mat);
		shader->SetUniform("u_proj", view.GetProjectionMatrix());
		shader->SetUniform("u_view", view.GetViewMatrix());

		if (frame.texture) {
			frame.texture->Bind();
		}
		else {
			defaultTexture->Bind();
		}

		frame.vaa->Draw();
	}
	renderTarget->BindAsRenderTarget(false);
}

void EditorCamera::DrawDraft()
{
	auto& defaultTexture = RenderStates::GetDefaultTexture();

	renderTarget->BindAsRenderTarget();

	//static glm::mat4 transform{ glm::translate(glm::mat4(1), {50, 50, 0})};
	static glm::mat4 transform{glm::mat4(1)};

	glm::mat4 view_mat = view.GetProjectionMatrix() * view.GetViewMatrix();

	std::shared_ptr<Shader> shader = RenderStates::GetDefaultShader3D();
	shader->Use();
	shader->SetUniform("u_model", transform);
	shader->SetUniform("u_projview", view_mat);

	glActiveTexture(GL_TEXTURE0);
	defaultTexture->Bind();

	for (auto& [key, frame] : Draft::frameMap)
	{
		//frame.vaa->SetPrimitiveType(key);
		frame.vaa->Draw();
	}
	for (auto& [k, v] : Draft::frameMap) {
		v.vaa->Clear();
	}
	renderTarget->BindAsRenderTarget(false);
}

void EditorCamera::DrawControls()
{
	if (Hierarchy::selectedObject.expired()) return;

	std::shared_ptr<GameObject> object = Hierarchy::selectedObject.lock();
	auto& transform = object->transform;
	auto viewDim = view.GetDimension();
	
	//Draft::InitFrameMap();
	if (editorCamera_i == 0)
	{
		if (viewDim == View::Dimension::_3D)
		{
			const Vector3 obj_center = transform->GetGlobalPosition3D();
			const Vector3 cam_center = view.GetPosition();
			auto size = transform->GetSize3D();
			float length = sqrtf((cam_center - obj_center).Length());
			const float axis_len = objectTransformer.axis_length * objectTransformer.axis_camera_scale * length;
			const float axis_w = objectTransformer.axis_width * objectTransformer.axis_camera_scale * length;

			{
				Draft d;

				// X
				d.SetColor(RGBA(1.0f, 0.1f, 0.1f, 1.0f));
				d.DrawLine(obj_center, axis_len, Vector3(0, 0, 0), axis_w);

				// Y
				d.SetColor(RGBA(0.1f, 1.0f, 0.1f, 1.0f));
				d.DrawLine(obj_center, axis_len, Vector3(0, 0, 90), axis_w);

				// Z
				d.SetColor(RGBA(0.1f, 0.1f, 1.0f, 1.0f));
				d.DrawLine(obj_center, axis_len, Vector3(0, -90, 0), axis_w);

				// Center
				d.SetColor(RGBA(.5f, 0.5f, 0.5f, 1.0f));
				d.DrawCube(obj_center, Vector3(axis_w + 1));

				DrawDraft(d);
			}
		}
		else {
			const Vector2 obj_center = transform->GetGlobalPosition();
			const Vector2 cam_center = view.GetPosition2D();
			const Vector2 size = transform->GetSize();
			//float length = sqrtf((cam_center - obj_center).Length());
			float length = 20.f / view.GetScale();
			const float axis_len = objectTransformer.axis_length * objectTransformer.axis_camera_scale * length;
			const float axis_w = objectTransformer.axis_width * objectTransformer.axis_camera_scale * length;

			{
				Draft d;

				// X
				d.SetColor(RGBA(1.0f, 0.1f, 0.1f, 0.6f));
				d.DrawLine(obj_center, axis_len, 0, axis_w);

				// Y
				d.SetColor(RGBA(0.1f, 1.0f, 0.1f, 0.6f));
				d.DrawLine(obj_center, axis_len, 90, axis_w);

				// Center
				d.SetColor(RGBA(.5f, 0.5f, 0.5f, 0.8f));
				d.DrawRect(obj_center, Vector3(axis_w + 1));

				DrawDraft(d);
			}
		}
	}
	else if (editorCamera_i == 1)
	{
		if (viewDim == View::Dimension::_3D)
		{
			const Vector3 obj_center = transform->GetGlobalPosition3D();
			const Vector3 cam_center = view.GetPosition();
			const Vector3 size = transform->GetSize3D();
			float length = sqrtf((cam_center - obj_center).Length());
			const float axis_len = objectTransformer.axis_length * objectTransformer.axis_camera_scale * length;
			const float axis_w = objectTransformer.axis_width * objectTransformer.axis_camera_scale * length;
			Vector3 cam_angle_pos = cam_center - obj_center;
			int __x__ = signbit(cam_angle_pos.x); 
			int __y__ = signbit(cam_angle_pos.y);
			int __z__ = signbit(cam_angle_pos.z);
			float __x_angle_start = __z__ ? 0 : 180;
			float __y_angle_start = __x__ ? 180 : 0;
			float __z_angle_start = __x__ ? 180 : 0;
			float __x_angle_end = __x_angle_start + (__z__ ? 1 : -1) * (__y__ ? -90 : 90);
			float __y_angle_end = __y_angle_start + (__x__ ? -1 : 1) * (__z__ ? -90 : 90);
			float __z_angle_end = __z_angle_start + (__x__ ? -1 : 1) * (__y__ ? -90 : 90);

			{
				Draft d;

				// X
				d.SetColor(RGBA(1.0f, 0.1f, 0.1f, 0.7f));
				d.DrawSegmentX(obj_center, axis_len, __x_angle_start, __x_angle_end, axis_len - axis_w, 64);
				
				// Y
				d.SetColor(RGBA(0.1f, 1.0f, 0.1f, 0.7f));
				d.DrawSegmentY(obj_center, axis_len, __y_angle_start, __y_angle_end, axis_len - axis_w, 64);
				
				// Z
				d.SetColor(RGBA(0.1f, 0.1f, 1.0f, 0.7f));
				d.DrawSegmentZ(obj_center, axis_len, __z_angle_start, __z_angle_end, axis_len - axis_w, 64);

				// X
				d.SetColor(RGBA(1.0f, 0.1f, 0.1f, 0.1f));
				d.DrawSegmentX(obj_center, axis_len, __x_angle_start, __x_angle_end, 0, 64);

				// Y
				d.SetColor(RGBA(0.1f, 1.0f, 0.1f, 0.1f));
				d.DrawSegmentY(obj_center, axis_len, __y_angle_start, __y_angle_end, 0, 64);

				// Z
				d.SetColor(RGBA(0.1f, 0.1f, 1.0f, 0.1f));
				d.DrawSegmentZ(obj_center, axis_len, __z_angle_start, __z_angle_end, 0, 64);


				Vector3 angle = transform->GetRotation3D() / std::numbers::pi_v<float> *180;
				{// X
					d.SetColor(HSVA(angle.x / 360.f, 1.f, 1.0f, 0.7f));
					float a = signbit(angle.x) ? (std::max(-360.f, angle.x)) : (std::min(360.f, angle.x));
					d.DrawSegmentWithFixedCountX(obj_center, axis_len - axis_w, 0, a, axis_len - axis_w - axis_w * 2, 64);
				}
				{// Y
					d.SetColor(HSVA(angle.y / 360.f, 1.f, 1.0f, 0.7f));
					float a = signbit(angle.y) ? (std::max(-360.f, angle.y)) : (std::min(360.f, angle.y));
					d.DrawSegmentWithFixedCountY(obj_center, axis_len - axis_w, 0, a, axis_len - axis_w - axis_w * 2, 64);
				}
				{// Z
					d.SetColor(HSVA(angle.z / 360.f, 1.f, 1.0f, 0.7f));
					float a = signbit(angle.z) ? (std::max(-360.f, angle.z)) : (std::min(360.f, angle.z));
					d.DrawSegmentWithFixedCountZ(obj_center, axis_len - axis_w, 0, a, axis_len - axis_w - axis_w * 2, 64);
				}
				DrawDraft(d);
			}
		}
		else {
			const Vector3 obj_center = transform->GetGlobalPosition3D();
			const Vector2 cam_center = view.GetPosition2D();
			const Vector2 size = transform->GetSize();
			//float length = sqrtf((cam_center - obj_center).Length());
			float length = 20.f / view.GetScale();
			const float axis_len = objectTransformer.axis_length * objectTransformer.axis_camera_scale * length;
			const float axis_w = objectTransformer.axis_width * objectTransformer.axis_camera_scale * length;

			{
				Draft d;

				d.SetColor(RGBA(1.0f, 0.1f, 0.1f, 0.6f));
				d.DrawSegmentZ(obj_center, axis_len, 0, 360, axis_len - axis_w, 64);

				float angle = transform->GetRotation() / std::numbers::pi_v<float> * 180;
				d.SetColor(HSVA(angle / 360.f, 1.f, 1.0f, 0.7f));
				float a = signbit(angle) ? (std::max(-360.f, angle)) : (std::min(360.f, angle));
				d.DrawSegmentWithFixedCountZ(obj_center, axis_len - axis_w, 0, a, axis_len - axis_w - axis_w*2, 64);

				DrawDraft(d);
			}
		}
	}
	else if (editorCamera_i == 2)
	{
		if (viewDim == View::Dimension::_3D) {

			const Vector3 obj_center = transform->GetGlobalPosition3D();
			const Vector3 size = transform->GetSize3D();

			Draft d;
			d.SetColor(RGBA::Red);
			d.DrawCubeFrame(obj_center, size + 1);
		
			glLineWidth(2);
		
			glEnable(GL_DEPTH_TEST);
			DrawDraft(d);
			glDisable(GL_DEPTH_TEST);
		
			glLineWidth(1);
		}

		else {

			const Vector2 obj_center = transform->GetGlobalPosition3D();
			const Vector2 size = transform->GetSize3D();

			Draft d;
			d.SetColor(RGBA::Red);
			d.DrawRectFrame(obj_center, size + 1);
		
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
	view.SetHeight(h);
	//GetGameObject()->transform->SetSize(view.GetSize());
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
	return view.GetRotationZ();
}

void EditorCamera::SetterScale(float s)
{
	view.SetScale(s);
}

float EditorCamera::GetterScale()
{
	return view.GetScale();
}

ObjectTransformer::Axes operator|(ObjectTransformer::Axis left, ObjectTransformer::Axis right)
{
	return ObjectTransformer::Axes(left) | ObjectTransformer::Axes(right);
}

ObjectTransformer::Axes operator|(ObjectTransformer::Axes left, ObjectTransformer::Axis right)
{
	return left | ObjectTransformer::Axes(right);
}

//DepthBuffer::DepthBuffer(GLsizei width, GLsizei height) :
//	width(width), height(height)
//{
//	// --- создаём framebuffer ---
//	glGenFramebuffers(1, &fbo);
//	glBindFramebuffer(GL_FRAMEBUFFER, fbo);
//
//	// --- создаём текстуру глубины ---
//	glGenTextures(1, &depthTex);
//	glBindTexture(GL_TEXTURE_2D, depthTex);
//	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F,
//		width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
//
//	// фильтрация без интерполяции (точное чтение глубины)
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
//
//	// --- прикрепляем текстуру к framebuffer ---
//	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
//		GL_TEXTURE_2D, depthTex, 0);
//
//	// не используем цветной буфер
//	glDrawBuffer(GL_NONE);
//	glReadBuffer(GL_NONE);
//
//	// --- проверка статуса фреймбуфера ---
//	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
//	{
//		fprintf(stderr, "[DepthBuffer] Ошибка: Framebuffer неполный!\n");
//	}
//
//	// --- сбрасываем биндинг ---
//	glBindFramebuffer(GL_FRAMEBUFFER, 0);
//	glBindTexture(GL_TEXTURE_2D, 0);
//}
//
//void DepthBuffer::Resize(GLsizei width, GLsizei height) 
//{
//	if (width == this->width && height == this->height)
//		return;
//
//	this->width = width;
//	this->height = height;
//
//	if (depthTex != 0)
//		glDeleteTextures(1, &depthTex);
//
//	// Создаём заново
//	glGenTextures(1, &depthTex);
//	glBindTexture(GL_TEXTURE_2D, depthTex);
//	glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT32F,
//		width, height, 0, GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
//	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
//
//	// Если depth buffer прикреплён к своему FBO
//	if (fbo != 0)
//	{
//		glBindFramebuffer(GL_FRAMEBUFFER, fbo);
//		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
//			GL_TEXTURE_2D, depthTex, 0);
//		glBindFramebuffer(GL_FRAMEBUFFER, 0);
//	}
//}
//
//void DepthBuffer::Update(GLuint tex)
//{
//	glBindFramebuffer(GL_READ_FRAMEBUFFER, tex);           // читаем из текущего (экрана)
//	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, fbo); // записываем в FBO с твоей depth-текстурой
//
//	glBlitFramebuffer(0, 0, width, height,
//		0, 0, width, height,
//		GL_DEPTH_BUFFER_BIT,
//		GL_NEAREST);
//
//	glBindFramebuffer(GL_FRAMEBUFFER, 0);
//}
//
//void DepthBuffer::Draw(std::shared_ptr<RenderTexture> renderTarget) {
//	renderTarget->BindAsRenderTarget();
//
//	glDisable(GL_DEPTH_TEST);
//	glDepthMask(GL_FALSE);
//
//	shader->Use();
//	//shader->SetUniform("uDepthTex", depthTex);
//	glActiveTexture(GL_TEXTURE0);
//	glBindTexture(GL_TEXTURE_2D, depthTex);
//
//	std::shared_ptr<VertexAdvanced> va = std::make_shared<VertexAdvanced>(PrimitiveType::Triangles);
//	auto vb_pos = VertexBuffer<Vector3>::Create(VertexFormat::Position);
//	auto vb_col = VertexBuffer<Vector2>::Create(VertexFormat::UV);
//	va->Add(vb_pos);
//	va->Add(vb_col);
//
//	vb_pos->Append({ -1.f, 1.f, -1.f });
//	vb_pos->Append({ 1.f, 1.f, -1.f });
//	vb_pos->Append({ 1.f, -1.f, -1.f });
//	//vb_pos->Append({ -1.f, -1.f, -1.f });
//
//	vb_col->Append({ 0, 0 });
//	vb_col->Append({ 1, 0 });
//	vb_col->Append({ 1, 1 });
//	//vb_col->Append({ 0, 1 });
//
//	va->Draw();
//
//	glDepthMask(GL_TRUE);
//	renderTarget->BindAsRenderTarget(false);
//}

CLASSREGISTER1CPP(EditorCamera)
ADDBASES(GraphicComponent)

DEFINEMETHOD(SetterHeight)
DEFINEMETHOD(GetterHeight)
DEFINEMETHOD(SetterRotation)
DEFINEMETHOD(GetterRotation)
DEFINEMETHOD(SetterScale)
DEFINEMETHOD(GetterScale)
//DEFINEMETHOD(SetterRenderTarget)
//DEFINEMETHOD(GetterRenderTarget)

DEFINEVAR(renderTarget)

DEFINESTATICVARSETTERGETTER(height, SetterHeight, GetterHeight)
DEFINESTATICVARSETTERGETTER(rotation, SetterRotation, GetterRotation)
DEFINESTATICVARSETTERGETTER(scale, SetterScale, GetterScale)
//DEFINESTATICVARSETTERGETTER(targetToDraw, SetterRenderTarget, GetterRenderTarget)

DEFINEVAR(target)
DEFINEVAR(depth)
DEFINEVAR(bgColor)
DEFINEVAR(gridVisible)

CLASSREGISTER2CPP