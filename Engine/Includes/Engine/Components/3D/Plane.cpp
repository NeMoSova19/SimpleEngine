#include "Plane.hpp"
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Engine/Graphics/Shader.hpp>

void Plane::Awake()
{
	Load();

	rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
	rs.rotation = GetGameObject()->transform->GetRotation3D();
	rs.scale = GetGameObject()->transform->GetSize3D() / 2.f;
}

void Plane::OnEditable(EditData)
{
	rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
	rs.rotation = GetGameObject()->transform->GetRotation3D();
	rs.scale = GetGameObject()->transform->GetSize3D() / 2.f;
}

void Plane::OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&)
{
	rs.shader = shader;
	rs.texture = texture;
	rs.normal = normalMap;
	rs.roughness = roughnessMap;
	rs.metallic = metallicMap;
	rs.ao = aoMap;
	if (prevColor != color) {
		ReColor();
	}
}

void Plane::Load()
{
	vaa->Reset();
	vaa->SetPrimitiveType(PrimitiveType::TriangleFan);
	
	auto vf_pos = std::make_shared<VertexBuffer<Vector3>>(VertexFormat::Position);
	auto vf_col = std::make_shared<VertexBuffer<RGBA>>(VertexFormat::Color);
	auto vf_uv = std::make_shared<VertexBuffer<Vector2>>(VertexFormat::UV);

	vaa->Add(std::dynamic_pointer_cast<IVertexBuffer>(vf_pos));
	vaa->Add(std::dynamic_pointer_cast<IVertexBuffer>(vf_col));
	vaa->Add(std::dynamic_pointer_cast<IVertexBuffer>(vf_uv));

	vf_pos->Append({ -1.f, 0.f,  1.f });
	vf_pos->Append({  1.f, 0.f,  1.f });
	vf_pos->Append({  1.f, 0.f, -1.f });
	vf_pos->Append({ -1.f, 0.f, -1.f });

	vf_uv->Append({ 0.f, 0.f });
	vf_uv->Append({ 1.f, 0.f });
	vf_uv->Append({ 1.f, 1.f });
	vf_uv->Append({ 0.f, 1.f });

	vf_col->Resize(4, color);
	prevColor = color;
}

void Plane::ReColor()
{
	auto vf_col = std::dynamic_pointer_cast<VertexBuffer<RGBA>>(vaa->Get(VertexFormat::Color));
	for (size_t i = 0; i < 4; i++)
	{
		vf_col->Set(i, color);
	}
	prevColor = color;
}

CLASSREGISTER1CPP(Plane)
PATHFORCOMPONENT("3D/")
DEFINEVAR(color)
DEFINEVAR(shader)
DEFINEVAR(texture)
DEFINEVAR(normalMap)
DEFINEVAR(roughnessMap)
DEFINEVAR(metallicMap)
DEFINEVAR(aoMap)
CLASSREGISTER2CPP