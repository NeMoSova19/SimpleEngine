#include <Engine/Components/Camera.hpp>
#include <Engine/System/Draft.hpp>
#include <Engine/Events/EventController.hpp>
#include <Engine/Events/MouseModule.hpp>
#include <Engine/System/PerformanceProfiler.hpp>
#include <ImGUI/ImGUI.hpp>

void Camera::Update()
{
}

void Camera::Awake() {
	auto go = gameObject.lock();

	auto me = go->GetComponent<Camera>();
	instances.push_back(me);
	index = instances.size() - 1;

	view.setSize(sf::Vector2f(renderTarget->getSize()));
	view.setCenter(go->transform->GetGlobalPosition(Transform::Point::LU));  // Центрируем камеру на начальные координаты
	view.setViewport({ 0,0,1,1 });  // Устанавливаем область экрана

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
	view.setCenter(go->transform->GetGlobalPosition(Transform::Point::CC));
}

void Camera::OnDraft(Draft& draft)
{
	draft.SetColor(RGBA::Red);
	draft.DrawRectFrame(GetGameObject()->transform->GetGlobalPosition(), { width / 1.f + 1.f, height / 1.f + 1.f });

	//draft.SetColor(RGBA::Yellow);
	//draft.DrawLine(GetGameObject()->transform->GetGlobalPosition(), MouseModule::GetMappedWindowPos());
	//draft.SetColor(RGBA::Red);
	//draft.DrawRay(GetGameObject()->transform->GetGlobalPosition(), (MouseModule::GetMappedWindowPos()- GetGameObject()->transform->GetGlobalPosition()).SetNormalize(), 200.f);
	//draft.DrawEllipse(GetGameObject()->transform->GetGlobalPosition(), width / 2.f, height / 2.f, 128);
}

Vector2 Camera::GetTopLeft() const
{
	return GetGameObject()->transform->GetGlobalPosition() - Vector2(width / 2, height / 2);
}

Vector2 Camera::GetBottomRight() const
{
	return GetGameObject()->transform->GetGlobalPosition() + Vector2(width / 2, height / 2);
}

float Camera::GetTop() const
{
	return GetGameObject()->transform->GetGlobalY() - height / 2 ;
}

float Camera::GetBottom() const 
{
	return GetGameObject()->transform->GetGlobalY() + height / 2 ;
}

float Camera::GetLeft() const 
{
	return GetGameObject()->transform->GetGlobalX() - width / 2 ;
}

float Camera::GetRight() const 
{
	return GetGameObject()->transform->GetGlobalX() + width / 2 ;
}

void Camera::Render()
{
	PerformanceProfiler prof("Camera::Render");
	if (!isActiveCamera) return;
	//sf::FloatRect rect = (sf::FloatRect)renderTarget->getViewport(view);

	renderTarget->setView(view);

	{ 
		Draft draft(this);
		draft.SetColor(bgColor);
		draft.DrawRect(GetGameObject()->transform->GetGlobalPosition(), { (float)width+1, (float)height+1 });

		float
			left = GetGameObject()->transform->GetGlobalPosition().x - width / 2,
			right = GetGameObject()->transform->GetGlobalPosition().x + width / 2,
			top = GetGameObject()->transform->GetGlobalPosition().y - height / 2,
			bottom = GetGameObject()->transform->GetGlobalPosition().y + height / 2;

		//const int count = 8;
		//
		//int stepx = int(right - left) / count;
		//float lleft = (int(left) / stepx) * stepx;
		//float ttop = (int(top) / stepx) * stepx;
		//int county = int(right - left) / stepx;

		
		int min_size = 25;
		int count_x = width / min_size;
		int count_y = height / min_size;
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

	{
		PerformanceProfiler prof(this->GetGameObject()->GetName()+"::Draw");
		EventController::CallComponents<GraphicComponent>(GameObject::GetRoot(), true,
			[this](std::shared_ptr<GraphicComponent> comp)
			{
				comp->GraphicUpdate();
				Draw(comp->va, comp->rs);
			});
	}

	{
		PerformanceProfiler prof(this->GetGameObject()->GetName()+"::OnDraft");
		EventController::CallComponents<GraphicComponent>(GameObject::GetRoot(), true,
			[this](std::shared_ptr<GraphicComponent> comp)
			{
				Draft draft(this);
				comp->OnDraft(draft);
				DrawDraft(draft);
			});
	}

	renderTarget->setView(renderTarget->getDefaultView());
}

void Camera::RenderAll()
{
	std::multimap<int8_t, std::shared_ptr<Camera>> sortedCameras;

	for (auto& u : instances) {
		if (u.expired()) continue;

		auto lock = u.lock();

		if (dynamic_cast<sf::RenderWindow*>(lock.get())) {
			lock->Render();
			continue;
		}

		sortedCameras.insert({ lock->depth, lock });
	}

	for (auto& [key, value] : sortedCameras) {
		value->Render();
	}

	{
		PerformanceProfiler prof("OnGUI");
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();

		EventController::CallComponents<GraphicComponent>(GameObject::GetRoot(), true,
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
	int
		dx = newSize.x - prevSize.x,
		dy = newSize.y - prevSize.y;
	Rect r{ -dx / 2.f, -dy / 2.f, dx / 2.f, dy / 2.f };
	auto vp = view.getViewport();
	Anchor anchor{ vp.left,vp.top,vp.left + vp.width,vp.top + vp.height };

	if (r.IsZero()) return;

	Vector2 size{ r.Minus().MultiplyTermWise(anchor.Minus()) };

	r.left *= 1 - anchor.Minimum.x;
	r.top *= 1 - anchor.Minimum.y;
	r.right *= anchor.Minimum.x;
	r.bottom *= anchor.Minimum.y;
	Vector2 delta = { r.left + r.right, r.top + r.bottom };

	this->width += size.x;
	this->height += size.y;
	view.setSize(width, height);

	//t->pos += delta;
}
