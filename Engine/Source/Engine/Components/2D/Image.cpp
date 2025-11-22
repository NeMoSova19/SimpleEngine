#include <Engine/Components/2D/Image.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Engine/Core/GameObject.hpp>
#include <Engine/Graphics/Shader.hpp>

void Image::OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates& rs)
{
	vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
	auto vb_pos = VertexBuffer<Vector2>::Create(VertexFormat::Position2D, 4);
	auto vb_col = VertexBuffer<RGBA>::Create(VertexFormat::Color, 4);
	auto vb_uv = VertexBuffer<Vector2>::Create(VertexFormat::UV, 4);
	vaa->Add(vb_pos);
	vaa->Add(vb_col);
	vaa->Add(vb_uv);

	auto& transform = GetGameObject()->transform;
	auto posByPivot = transform->GetPosition(ITransform::Type::Global);
	auto size_2 = transform->GetSize() / 2.f;

	vb_pos->Set(0, posByPivot - size_2);
	vb_pos->Set(1, posByPivot + Vector2(size_2.x, -size_2.y));
	vb_pos->Set(2, posByPivot + size_2);
	vb_pos->Set(3, posByPivot + Vector2(-size_2.x, size_2.y));

	vb_col->Resize(4, col);

	rs.texture = texture;
	rs.shader = shader;
	//rs.material = material;

	vb_uv->Set(0, { 0,0 });
	vb_uv->Set(1, { 1,0 });
	vb_uv->Set(2, { 1,1 });
	vb_uv->Set(3, { 0,1 });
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

CLASSREGISTER1CPP(Image)
PATHFORCOMPONENT("2D/")
ADDBASES(GraphicComponent)
DEFINEVAR(col)
DEFINEVAR(texture)
DEFINEVAR(shader)
//DEFINEVAR(material)
//DEFINEVAR(sourceImage)
CLASSREGISTER2CPP