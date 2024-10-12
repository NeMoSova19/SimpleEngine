#include <Engine/Components/Camera.hpp>


void Camera::Awake() {
	//Image::Awake();

	Logger::LogDbg("Camera Created");
	auto go = gameObject.lock();

	auto me = go->GetComponent<Camera>();
	instances.push_back(me);
	index = instances.size() - 1;

	// Инициализация sf::View с размером камеры

	view.setSize(sf::Vector2f(renderTarget->getSize()));
	view.setCenter(go->transform->GetGlobalPosition(Transform::Point::LU));  // Центрируем камеру на начальные координаты
	view.setViewport({ 0,0,1,1 });  // Устанавливаем область экрана
}

void Camera::OnDestroy() {
	Logger::LogDbg("Component Camera Deleted");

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

void Camera::OnDraw(sf::VertexArray&, RenderStates&)
{
}

void Camera::OnDraft(sf::VertexArray& va, RenderStates&)
{
	va.setPrimitiveType(sf::PrimitiveType::LineStrip);
	va.resize(5);

	Vector2 center = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::CC);
	int64_t width = this->width, height = this->height;

	va[0].position = center + Vector2(-width/2-1, -height/2-1);
	va[1].position = center + Vector2(width/2+1, -height/2-1);
	va[2].position = center + Vector2(width/2+1, height/2+1);
	va[3].position = center + Vector2(-width/2-1, height/2+1);
	va[4].position = va[0].position;

	va[0].color = va[1].color = va[2].color = va[3].color = va[4].color = RGBA::Red;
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
