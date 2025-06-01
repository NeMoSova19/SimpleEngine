#include <Engine/Components/2D/Image.hpp>
#include <Engine/Components/2D/Transform.hpp>


void Image::OnDraw(std::shared_ptr<Vertex2DArray>& va, RenderStates& rs)
{
	va->SetPrimitiveType(PrimitiveType::TriangleFan);
	va->Resize(4);

	(*va)[0].position = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::LU);
	(*va)[1].position = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::RU);
	(*va)[2].position = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::RD);
	(*va)[3].position = GetGameObject()->transform->GetPosition(Transform::Type::Global, Transform::Point::LD);

	(*va)[0].color = (*va)[1].color = (*va)[2].color = (*va)[3].color = col;

	rs.texture = texture;
	rs.shader = shader;
	rs.material = material;
	
	//float
	//	a = sourceImage.topLeft.x,
	//	b = sourceImage.topLeft.y,
	//	c = sourceImage.bottomRight.x,
	//	d = sourceImage.bottomRight.y;
	//Vector2 ts = rs.texture->getSize();
	//
	//va[0].texCoords = { a, b };
	//va[1].texCoords = { ts.x - c, b };
	//va[2].texCoords = { ts.x - c, ts.y - d };
	//va[3].texCoords = { a, ts.y - d };

	(*va)[0].uv = { 0,0 };
	(*va)[1].uv = { 1,0 };
	(*va)[2].uv = { 1,1 };
	(*va)[3].uv = { 0,1 };

	va->Update();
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
	return 0; // sourceImage.texture.getSize();
}