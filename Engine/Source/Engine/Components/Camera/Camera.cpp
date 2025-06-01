#include <Engine/Core/Draft.hpp>
#include <Engine/Components/Camera/Camera.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/Debug/PerformanceProfiler.hpp>
#include <Engine/Components/Physics/Collider.hpp>
#include <Engine/Window/Window.hpp>
#include <Engine/Graphics/Material.hpp>

#ifdef SIMPLE_EDITOR
#include <Editor/Components/OverViewPortGUI.hpp>
#include <Editor/Components/ViewportGUI.hpp>
#endif

void Camera::Update()
{
	if (target.expired()) return;

	GetGameObject()->transform->SetGlobalPosition(target.lock()->transform->GetGlobalPosition());
}

#ifdef SIMPLE_EDITOR
void Camera::OnMouseMove(MouseData md)
{
	if (!GetActive()) return;
	auto go = GetGameObject();
	if (!go) return;
	if (go->GetName() != "EditorCamera") return;

	bool contains{ false };
	if (std::shared_ptr<Window> w_ptr = std::dynamic_pointer_cast<Window>(renderTarget))
	{
		contains = w_ptr->ContainsPoint(md.windowPosition);
	}
	else if (std::shared_ptr<RenderTexture> w_ptr = std::dynamic_pointer_cast<RenderTexture>(renderTarget)) {
		for (auto viewPort : ViewportGUI::allOpenedViewports) {
			if (viewPort->renderTarget == w_ptr) {
				contains |= viewPort->ContainsPoint(md.windowPosition);
			}
		}
	}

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

void Camera::OnMouseWheel(MouseData md)
{
	if (!GetActive()) return;
	auto go = GetGameObject();
	if (go->GetName() != "EditorCamera") return;

	bool contains{ false };
	if (std::shared_ptr<Window> w_ptr = std::dynamic_pointer_cast<Window>(renderTarget))
	{
		contains = w_ptr->ContainsPoint(md.windowPosition);
	}
	else if (std::shared_ptr<RenderTexture> w_ptr = std::dynamic_pointer_cast<RenderTexture>(renderTarget)) {
		for (auto viewPort : ViewportGUI::allOpenedViewports) {
			if (viewPort->renderTarget == w_ptr) {
				contains |= viewPort->ContainsPoint(md.windowPosition);
			}
		}
	}

	if (!contains) return;

	//Vector2 m1 = ScreenToWorld(md.windowPosition);
	//Vector2 cPos = go->transform->GetGlobalPosition();
	float dScale = 1;
	if (md.wheel.y > 0) {
		dScale = 0.97f;
	}
	else {
		dScale = 1.03f;
	}
	//SetScale(view.GetScale() * dScale);
	//
	//go->transform->Move((cPos - m1) * (1 - dScale));
	
	float newScale = view.GetScale() * dScale;

	if (newScale < 0.01f) newScale = 0.01f;
	if (newScale > 10000.f) newScale = 10000.f;

	view.ZoomToPoint(newScale, -NormalizePointOnScreen(md.windowPosition));
	go->transform->SetGlobalPosition(view.GetPosition());
}
#endif

void Camera::OnEditable(EditData ed)
{
	//view.SetPosition(gameObject.lock()->transform->GetGlobalPosition());
}

void Camera::Awake() {
	auto go = gameObject.lock();

	instances.emplace_front(this);
	index = instances.begin();

	camera_sub += MouseModule::onMouseMove.Add(this, &Camera::OnMouseMove);
	camera_sub += MouseModule::onMouseWheel.Add(this, &Camera::OnMouseWheel);
}

void Camera::OnDestroy() {
	instances.erase(index);
}

#ifdef SIMPLE_EDITOR
void Camera::OnDraft(Draft& draft)
{
	if (!GetActive()) return;

	draft.SetColor(RGBA::Red);
	
	draft.DrawRectFrame(view.GetPosition(), view.GetSize());
}
#endif

void Camera::SetHeight(float h) {
	view.SetHeight(h);
	GetGameObject()->transform->SetSize(view.GetSize());
}

void Camera::SetScale(float s)
{
	if (s < 0.01f) s = 0.01f;
	if (s > 10000.f) s = 10000.f;
	view.SetScale(s);
}

std::shared_ptr<Camera> Camera::GetActiveCamera()
{
#ifdef SIMPLE_EDITOR
	if (OverViewPortGUI::physicsActive || OverViewPortGUI::pause) {
		for (auto& cam : instances) {
			if (!cam->GetActive() || !cam->GetGameObject()->GetActive()) continue;
			if (cam->GetActive() && cam != instances.back()) return cam->GetGameObject()->GetComponent<Camera>();
		}
	}
	else {
		instances.back()->GetGameObject()->GetComponent<Camera>();
	}
#else
	for (auto& cam : instances) {
		if (!cam->GetActive() || !cam->GetGameObject()->GetActive()) continue;
		if (cam->GetActive()) return cam->GetGameObject()->GetComponent<Camera>();
	}
#endif
	return nullptr;
}

View2D Camera::GetView()
{
	return view;
}

void Camera::Render()
{
	if (!GetActive()) return;

	if (renderTarget) {
		renderTarget->Clear(bgColor);
	}
	else {
		renderTarget = Window::allOpenedWindows.back()->GetSharedPtr<RenderTarget>();
	}

	Vector2 size = view.GetSize();
	Vector2 pos = view.GetPosition();

	{ 
		Vector2 rsize = size / view.GetScale();
		Draft draft(this);
		draft.SetColor(bgColor);
		draft.DrawRect(pos, rsize + Vector2{ 1,1 });

#ifdef SIMPLE_EDITOR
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
			int real_cell_size = (int)powf(2,lod) * min_size;

			float start_x = (int(left / real_cell_size)) * real_cell_size;
			float start_y = (int(top  / real_cell_size)) * real_cell_size;

			int count_x = int(rsize.x / real_cell_size);
			int count_y = int(rsize.y / real_cell_size);

			// Additional
			int ad_real_cell_size = (int)powf(2, lod - 1) * min_size;

			float ad_start_x = (int(left / ad_real_cell_size)) * ad_real_cell_size;
			float ad_start_y = (int(top  / ad_real_cell_size)) * ad_real_cell_size;

			int ad_count_x = int(rsize.x / ad_real_cell_size);
			int ad_count_y = int(rsize.y / ad_real_cell_size);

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

			draft.SetColor({ 0.0f,0.0f,0.0f, (1.f - percent_lod)/2.f });
			for (int i = 0; i <= ad_count_x; i++)
			{
				draft.DrawLine({ ad_start_x + ad_real_cell_size * i, top }, { ad_start_x + ad_real_cell_size * i, bottom });
			}
			for (int i = 0; i <= ad_count_y; i++)
			{
				draft.DrawLine({ left, ad_start_y + ad_real_cell_size * i }, { right, ad_start_y + ad_real_cell_size * i });
			}
		}
#endif
		DrawDraft(draft);
	}

	{
		PerformanceProfiler pp(std::format("{}::Draw",GetGameObject()->GetName().string()));
		EventController::CallAllComponents<GraphicComponent>(
			[this](std::shared_ptr<GraphicComponent> comp)
			{
				comp->GraphicUpdate();
				if (comp->va->Empty()) return;
				Draw(comp->va, comp->rs);
			});
	}

	{
		PerformanceProfiler pp(std::format("{}::Draft", GetGameObject()->GetName().string()));

		Draft draft(this);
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
	std::multimap<int8_t, Camera*> sortedCameras;

#ifdef SIMPLE_EDITOR
	if (OverViewPortGUI::physicsActive || OverViewPortGUI::pause) {
#endif
		for (auto& cam : instances) {
			if (!cam->GetActive() || !cam->GetGameObject()->GetActive()) continue;

			sortedCameras.emplace(cam->depth, cam);
		}

		for (auto [key, value] : sortedCameras) {
			value->Render();
		}
#ifdef SIMPLE_EDITOR
	}
	else {
		for (auto cam : instances) {
			if (!cam->GetActive() || !cam->GetGameObject()->GetActive()) continue;
			cam->Render();
		}
	}
#endif

	Window::allOpenedWindows.front()->BindAsRenderTarget();
	{
		PerformanceProfiler pp("OnGui");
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
	Window::allOpenedWindows.front()->BindAsRenderTarget(false);
}

std::shared_ptr<Camera> Camera::GetActiveCameraContainingPoint(Vector2 point)
{
#ifdef SIMPLE_EDITOR
	if (OverViewPortGUI::physicsActive || OverViewPortGUI::pause) {
		for (auto cam : instances) {
			if (!cam->GetActive() || !cam->GetGameObject()->GetActive()) continue;

			std::shared_ptr<RenderTarget> ptr = cam->renderTarget;
			if (std::shared_ptr<Window> w_ptr = std::dynamic_pointer_cast<Window>(ptr)) {
				if (w_ptr->ContainsPoint(point))
					return cam->GetGameObject()->GetComponent<Camera>();
			}
			else if (std::shared_ptr<RenderTexture> w_ptr = std::dynamic_pointer_cast<RenderTexture>(ptr)) {
				for (auto viewPort : ViewportGUI::allOpenedViewports) {
					if (viewPort->renderTarget == w_ptr) {
						if (viewPort->ContainsPoint(point))
							return cam->GetGameObject()->GetComponent<Camera>();
					}
				}
			}
		}
	}
	else {
		auto cam = instances.back();
		std::shared_ptr<RenderTarget> ptr = cam->renderTarget;
		if (std::shared_ptr<Window> w_ptr = std::dynamic_pointer_cast<Window>(ptr)) {
			if (w_ptr->ContainsPoint(point))
				return cam->GetGameObject()->GetComponent<Camera>();
		}
		else if (std::shared_ptr<RenderTexture> w_ptr = std::dynamic_pointer_cast<RenderTexture>(ptr)) {
			for (auto viewPort : ViewportGUI::allOpenedViewports) {
				if (viewPort->renderTarget == w_ptr) {
					if (viewPort->ContainsPoint(point))
						return cam->GetGameObject()->GetComponent<Camera>();
				}
			}
		}
	}
#else
	for (auto cam : instances) {
		if (!cam->GetActive() || !cam->GetGameObject()->GetActive()) continue;

		RenderTarget* ptr = cam->renderTarget;
		if (Window* w_ptr = dynamic_cast<Window*>(ptr)) {
			if (w_ptr->ContainsPoint(point))
				return cam->GetGameObject()->GetComponent<Camera>();
		}
		else if (std::shared_ptr<RenderTexture> w_ptr = std::dynamic_pointer_cast<RenderTexture>(ptr)) {
			for (auto viewPort : ViewportGUI::allOpenedViewports) {
				if (viewPort->renderTarget == w_ptr) {
					if (viewPort->ContainsPoint(point))
						return cam->GetGameObject()->GetComponent<Camera>();
				}
			}
		}
	}
#endif
	return nullptr;
}

std::shared_ptr<Camera> Camera::GetCameraOnRenderTarget(std::shared_ptr<RenderTarget> target)
{
	for (auto cam : Camera::instances) {
		if (cam->renderTarget == target) {
			return cam->GetGameObject()->GetComponent<Camera>();
		}
	}
	return nullptr;
}

Vector2 Camera::WorldToScreen(const Vector2& worldPos) const
{
	if (renderTarget)
	{
		Vector2 pos, size;

		// Определяем позицию и размер области отображения
		if (std::shared_ptr<Window> w_ptr = std::dynamic_pointer_cast<Window>(renderTarget))
		{
			size = w_ptr->GetSize();
			// Для Window позиция всегда (0,0)
		}
		else if (std::shared_ptr<RenderTexture> w_ptr = std::dynamic_pointer_cast<RenderTexture>(renderTarget)) {
			for (auto viewPort : ViewportGUI::allOpenedViewports) {
				if (viewPort->renderTarget == w_ptr) {
					size = viewPort->GetSize();
					pos = viewPort->GetPosition();
					break;
				}
			}
		}

		// Получаем матрицу вида-проекции (важен порядок умножения!)
		glm::mat4 viewProjMatrix = view.GetProjectionMatrix() * view.GetViewMatrix();

		// Применяем преобразование к мировой позиции
		glm::vec4 clipSpacePos = viewProjMatrix * glm::vec4(worldPos.x, worldPos.y, 0.0f, 1.0f);

		// Преобразуем в NDC (Normalized Device Coordinates)
		glm::vec3 ndcPos = glm::vec3(clipSpacePos) / clipSpacePos.w;

		// Преобразуем NDC в экранные координаты
		Vector2 screenPos;
		screenPos.x = ((ndcPos.x + 1.0f) * 0.5f * size.x) + pos.x;
		screenPos.y = ((1.0f - ndcPos.y) * 0.5f * size.y) + pos.y;

		return screenPos;
	}
	return worldPos; // Если renderTarget не задан
}

Vector2 Camera::ScreenToWorld(const Vector2& screenPos) const
{
	if (renderTarget) {
		Vector2 pos, size;

		if (std::shared_ptr<Window> w_ptr = std::dynamic_pointer_cast<Window>(renderTarget))
		{
			size = w_ptr->GetSize();
		}
		else if (std::shared_ptr<RenderTexture> w_ptr = std::dynamic_pointer_cast<RenderTexture>(renderTarget)) {
			for (auto viewPort : ViewportGUI::allOpenedViewports) {
				if (viewPort->renderTarget == w_ptr) {
					size = viewPort->GetSize();
					pos = viewPort->GetPosition();
					break;
				}
			}
		}

		Vector2 normalizedScreenPos = screenPos - pos - size / 2;
		normalizedScreenPos.DivideTermWise(size / 2);
		normalizedScreenPos.y *= -1;
		
		auto res = glm::inverse(view.GetProjectionMatrix() * view.GetViewMatrix()) * glm::vec4(normalizedScreenPos.x, normalizedScreenPos.y, 0, 1);

		return Vector2(res.x, res.y);
	}
	return screenPos;
}

Vector2 Camera::NormalizePointOnScreen(const Vector2& screenPos) const
{
	if (renderTarget) {
		Vector2 pos, size;

		if (std::shared_ptr<Window> w_ptr = std::dynamic_pointer_cast<Window>(renderTarget))
		{
			size = w_ptr->GetSize();
		}
		else if (std::shared_ptr<RenderTexture> w_ptr = std::dynamic_pointer_cast<RenderTexture>(renderTarget)) {
			for (auto viewPort : ViewportGUI::allOpenedViewports) {
				if (viewPort->renderTarget == w_ptr) {
					size = viewPort->GetSize();
					pos = viewPort->GetPosition();
					break;
				}
			}
		}

		Vector2 normalizedScreenPos = screenPos - pos - size / 2;
		normalizedScreenPos.DivideTermWise(size / 2);
		normalizedScreenPos.y *= -1;

		return normalizedScreenPos;
	}
	return 0;
}








void Camera::Draw(std::shared_ptr<Vertex2DArray> const& va, RenderStates rs)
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

void Camera::DrawDraft(Draft const& draft)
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

void Camera::SetterHeight(float h)
{
	view.SetHeight(h);
	GetGameObject()->transform->SetSize(view.GetSize());
}

float Camera::GetterHeight()
{
	return view.GetHeight();
}

void Camera::SetterRotation(float r)
{
	view.SetRotation(r);
}

float Camera::GetterRotation()
{
	return view.GetRotation();
}

void Camera::SetterScale(float s)
{
	view.SetScale(s);
}

float Camera::GetterScale()
{
	return view.GetScale();
}

//void Camera::SetterRenderTarget(std::shared_ptr<RenderTexture> rt)
//{
//	renderTarget
//}
//
//float Camera::GetterRenderTarget()
//{
//	return 0.0f;
//}
