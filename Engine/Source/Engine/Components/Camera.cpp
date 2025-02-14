#include <Engine/Components/Camera.hpp>
#include <Engine/System/Draft.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/System/PerformanceProfiler.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Editor/Components/OverViewPortGUI.hpp>
#include <Engine/Components/Physics/Collider.hpp>

void Camera::Update()
{
}

void Camera::FixedUpdate()
{
}

void Camera::OnMouseMove(MouseData md)
{
	if (!GetActive()) return;
	if (GetGameObject()->GetName() != "EditorCamera") return;

	if (md.keys[(int)MouseData::MouseButton::Middle] == MouseData::ButtonState::Press) {

		//Vector2 rsize = Vector2(height / aspectRatio.y * aspectRatio.x, height) * scale;
		//Vector2 pos = GetGameObject()->transform->GetGlobalPosition();
		//float
		//	left = pos.x - rsize.x / 2,
		//	right = pos.x + rsize.x / 2,
		//	top = pos.y - rsize.y / 2,
		//	bottom = pos.y + rsize.y / 2;
		//
		//if (md.mappedPosition.x >= left && md.mappedPosition.x <= right && md.mappedPosition.y >= top && md.mappedPosition.y <= bottom) {
		auto winSize = Windower::GetSize();
		auto viewSize = renderTarget->getSize();
		auto realSize = Vector2(height / viewSize.y * viewSize.x, height) * scale;
		auto delta = Vector2::MultiplyTermWise(Vector2::DivideTermWise(-md.delta, winSize), realSize);
		GetGameObject()->transform->Move(delta);

		//}
	}
}

void Camera::OnMouseWheel(MouseData md)
{
	if (!GetActive()) return;
	if (GetGameObject()->GetName() != "EditorCamera") return;

	//Vector2 rsize = Vector2(height / aspectRatio.y * aspectRatio.x, height) * scale;
	//Vector2 pos = GetGameObject()->transform->GetGlobalPosition();
	//float
	//	left = pos.x - rsize.x / 2,
	//	right = pos.x + rsize.x / 2,
	//	top = pos.y - rsize.y / 2,
	//	bottom = pos.y + rsize.y / 2;
	//
	//if (md.mappedPosition.x >= left && md.mappedPosition.x <= right && md.mappedPosition.y >= top && md.mappedPosition.y <= bottom) {
	if (md.wheel.y > 0) {
		SetScale(scale * 0.95);
	}
	else {
		SetScale(scale * 1.05);
	}
	//}
}

void Camera::Awake() {
	auto go = gameObject.lock();

	auto me = go->GetComponent<Camera>();
	instances.push_back(me);
	index = instances.size() - 1;

	//view.setSize(sf::Vector2f(renderTarget->getSize()));
	//view.setSize(size.x * scale, size.y * scale);
	//view.setCenter(go->transform->GetGlobalPosition(Transform::Point::LU));  // Центрируем камеру на начальные координаты
	//view.setViewport({ view_x, view_y, view_w, view_h });  // Устанавливаем область экрана

	//if (isShaderLoaded) return;
	//isShaderLoaded = true;
	//if (!shader.loadFromFile("Shaders/3.vert", "Shaders/3.frag")) 
	//{
	//
	//}
}

void Camera::OnDestroy() {
	if (!instances.empty()) {
		if (index != instances.size() - 1) {
			instances[index] = instances.back();
			instances[index].lock()->index = index;
		}
		instances.pop_back();
	}
}

void Camera::OnEditable(EditData data)
{
	if (data.state == data.Resize) return;

	auto go = gameObject.lock();
	//view.setCenter(go->transform->GetGlobalPosition(Transform::Point::CC));
}

void Camera::OnDraft(Draft& draft)
{
	if (!GetActive()) return;
	draft.SetColor(RGBA::Red);
	auto size = renderTarget->getSize();
	draft.DrawRectFrame(GetGameObject()->transform->GetGlobalPosition(), Vector2(height / size.y * size.x, height) * scale + Vector2{ 1,1 });

	//draft.SetColor(RGBA::Yellow);
	//draft.DrawLine(GetGameObject()->transform->GetGlobalPosition(), MouseModule::GetMappedWindowPos());
	//draft.SetColor(RGBA::Red);
	//draft.DrawRay(GetGameObject()->transform->GetGlobalPosition(), (MouseModule::GetMappedWindowPos()- GetGameObject()->transform->GetGlobalPosition()).SetNormalize(), 200.f);
	//draft.DrawEllipse(GetGameObject()->transform->GetGlobalPosition(), width / 2.f, height / 2.f, 128);
}

Vector2 Camera::GetTopLeft() const
{
	auto size = renderTarget->getSize();
	return GetGameObject()->transform->GetGlobalPosition() - Vector2(height / size.y * size.x, height) / 2;
}

Vector2 Camera::GetBottomRight() const
{
	auto size = renderTarget->getSize();
	return GetGameObject()->transform->GetGlobalPosition() + Vector2(height / size.y * size.x, height) / 2;
}

float Camera::GetTop() const
{
	return GetGameObject()->transform->GetGlobalY() - height / 2;
}

float Camera::GetBottom() const 
{
	return GetGameObject()->transform->GetGlobalY() + height / 2;
}

float Camera::GetLeft() const 
{
	auto size = renderTarget->getSize();
	return GetGameObject()->transform->GetGlobalX() - height / size.y * size.x / 2;
}

float Camera::GetRight() const 
{
	auto size = renderTarget->getSize();
	return GetGameObject()->transform->GetGlobalX() + height / size.y * size.x / 2;
}

void Camera::Render()
{
	PerformanceProfiler prof("Camera::Render");
	if (!GetActive()) return;
	//sf::FloatRect rect = (sf::FloatRect)renderTarget->getViewport(view);

	//sf::View view;
	auto size = renderTarget->getSize();
	view.setSize(height / size.y * size.x * scale, height * scale);
	view.setCenter(gameObject.lock()->transform->GetGlobalPosition(Transform::Point::LU));  // Центрируем камеру на начальные координаты
	view.setViewport({ view_x, view_y, view_w, view_h });  // Устанавливаем область экрана
	view.setRotation(0);

	renderTarget->setView(view);

	{ 
		Vector2 rsize = Vector2(height / size.y * size.x, height) * scale;
		Draft draft(this);
		Draft draft1(this);
		draft.SetColor(bgColor);
		draft1.SetColor(bgColor);
		draft1.DrawRect(GetGameObject()->transform->GetGlobalPosition(), rsize + Vector2{ 1,1 });
		DrawDraft(draft1);

		view.setRotation(rotation);
		renderTarget->setView(view);

		if (gridVisible) 
		{
			float
				left = GetGameObject()->transform->GetGlobalPosition().x - rsize.x / 2,
				right = GetGameObject()->transform->GetGlobalPosition().x + rsize.x / 2,
				top = GetGameObject()->transform->GetGlobalPosition().y - rsize.y / 2,
				bottom = GetGameObject()->transform->GetGlobalPosition().y + rsize.y / 2;


			int min_size = 25;
			int count_x = rsize.x / min_size;
			int count_y = rsize.y / min_size;
			while (count_x > 10 && count_y > 10) {
				count_x = count_x >> 1;
				count_y = count_y >> 1;
				min_size = min_size << 1;
			}

			float lleft = (int(left) / min_size) * min_size;
			float ttop = (int(top) / min_size) * min_size;

			draft.SetColor({ 0,0,0,80 });
			for (int i = 0; i <= count_x; i++)
			{
				draft.DrawLine({ lleft + min_size * i, top }, { lleft + min_size * i, bottom });
			}
			for (int i = 0; i <= count_y; i++)
			{
				draft.DrawLine({ left, ttop + min_size * i }, { right, ttop + min_size * i });
			}
			DrawDraft(draft);
		}
		
	}

	

	{
		PerformanceProfiler prof(this->GetGameObject()->GetName()+"::Draw");
		EventController::CallAllComponents<GraphicComponent>(
			[this](std::shared_ptr<GraphicComponent> comp)
			{
				comp->GraphicUpdate();
				Draw(comp->va, comp->rs);
			});
	}

	{
		PerformanceProfiler prof(this->GetGameObject()->GetName()+"::OnDraft");
		EventController::CallAllComponents<GraphicComponent>(
			[this](std::shared_ptr<GraphicComponent> comp)
			{
				if (comp.get() != this)
				{
					Draft draft(this);
					comp->OnDraft(draft);
					DrawDraft(draft);
				}
			});
			Draft draft(this);
			Collider::OnDraftColliders(draft);
			DrawDraft(draft);
	}

	renderTarget->setView(renderTarget->getDefaultView());
}

void ShowDockSpace() {
	// Создаем главное окно, которое занимает весь экран
	static bool showDockSpace = true;
	if (showDockSpace) {
		ImGui::SetNextWindowPos(ImVec2(0, 0)); // Устанавливаем позицию в левый верхний угол
		ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize); // Устанавливаем размер окна равным размеру экрана
		
		// Убираем отступы и другие стили
		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f); // Убираем скругление углов
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f); // Убираем границы
		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f)); // Убираем внутренние отступы окна
		//ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(0.0f, 0.0f)); // Убираем отступы для виджетов
		ImGui::PushStyleVar(ImGuiStyleVar_DockingSeparatorSize, 0.0f); // Убираем разделители док-пространства


		// Делаем фон док-пространства прозрачным
		ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));
		ImGui::PushStyleColor(ImGuiCol_::ImGuiCol_DockingEmptyBg, ImVec4(0.0f, 0.0f, 0.0f, 0.0f));

		ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar |
			ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus |
			ImGuiWindowFlags_NoNavFocus;

		ImGui::Begin("DockSpace", &showDockSpace, windowFlags);

		// Создаем DockSpace
		ImGuiID dockspaceID = ImGui::GetID("MyDockSpace");
		ImGui::DockSpace(dockspaceID, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_None);

		ImGui::End();

		// Восстанавливаем стиль
		ImGui::PopStyleColor(2); // Возвращаем цвет фона
		ImGui::PopStyleVar(4);  // Возвращаем стиль
	}
}

void Camera::RenderAll()
{
	std::multimap<int8_t, std::shared_ptr<Camera>> sortedCameras;

	Windower::GetRenderTarget()->setActive(false);

	if (OverViewPortGUI::physicsActive || OverViewPortGUI::pause) {
		for (auto& u : instances) {
			if (u.expired()) continue;

			auto lock = u.lock();

			sortedCameras.insert({ lock->depth, lock });
		}

		for (auto& [key, value] : sortedCameras) {
			value->Render();
		}
	}
	else {
		for (auto& cam : instances) {
			cam.lock()->Render();
			break;
		}
	}

	Windower::GetRenderTarget()->setActive();
	{
		PerformanceProfiler prof("OnGUI");
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();
		ShowDockSpace();

		EventController::CallAllComponents<GraphicComponent>(
			[](std::shared_ptr<GraphicComponent> comp)
			{
				comp->OnGUI();
			});
	}
}

std::shared_ptr<Camera> Camera::GetActiveCameraContainingPoint(Vector2 point)
{
	std::multimap<int8_t, std::shared_ptr<Camera>> sortedCameras;

	for (auto& u : instances) {
		if (u.expired()) continue;

		auto lock = u.lock();

		sortedCameras.insert({ lock->depth, lock });
	}

	std::shared_ptr<Camera> selectedCamera = nullptr;

	for (auto& [key, value] : sortedCameras) {
		sf::FloatRect rect = (sf::FloatRect)value->renderTarget->getViewport(value->view);
		Vector2 d = point - Vector2(rect.left, rect.top);
		if (d.x >= 0 && d.y >= 0 && d.x <= rect.width && d.y <= rect.height)
		{
			selectedCamera = value;
		}
	}

	return selectedCamera;
}

void Camera::OnWindowResized(Vector2 prevSize, Vector2 newSize)
{
	//Vector2 dsize = Vector2::DivideTermWise(newSize, prevSize);
	//
	//this->size.MultiplyTermWise(dsize);
	//view.setSize(size.x * scale, size.y * scale);
	//view.setViewport({ view_x, view_y, view_w, view_h });
}
