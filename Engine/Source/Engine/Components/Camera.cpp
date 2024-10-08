#include <Engine/Components/Camera.hpp>

void Camera::OnEditable(EditData data)
{
	if (data.state == data.Resize) return;

	auto go = gameObject.lock();
	view.setCenter(go->transform->GetGlobalPosition(Transform::Point::CC));
}



void Camera::OnDrawEditor(sf::VertexArray& va)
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

void Camera::OnDraw(sf::VertexArray&, RenderStates&)
{
}
