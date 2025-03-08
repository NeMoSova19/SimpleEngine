#include <Engine/Components/2D/Image.hpp>
#include <Engine/Components/2D/Transform.hpp>


void Image::OnDraw(sf::VertexArray& va, RenderStates& rs)
{
	va.setPrimitiveType(sf::PrimitiveType::TriangleFan);
	va.resize(4);

	va[0].position = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::LU);
	va[1].position = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::RU);
	va[2].position = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::RD);
	va[3].position = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::LD);

	va[0].color = col;
	va[1].color = col;
	va[2].color = col;
	va[3].color = col;

	rs.texture = &sourceImage.texture;
	float
		a = sourceImage.topLeft.x,
		b = sourceImage.topLeft.y,
		c = sourceImage.bottomRight.x,
		d = sourceImage.bottomRight.y;
	Vector2 ts = rs.texture->getSize();

	va[0].texCoords = { a, b };
	va[1].texCoords = { ts.x - c, b };
	va[2].texCoords = { ts.x - c, ts.y - d };
	va[3].texCoords = { a, ts.y - d };

}

void Image::SetColor(RGBA color)
{
	this->col = color;
}

RGBA Image::GetColor()
{
	return col;
}

Vector2 Image::GetImageSize()
{
	return sourceImage.texture.getSize();
}