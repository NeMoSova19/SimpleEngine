#include "Test.hpp"
#include <Engine/Core/GameObject.hpp>
#include <Engine/Core/ITransform.hpp>
#include <Engine/Graphics/Shader.hpp>

void Test::Awake() 
{
	//rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
	//
	//va3d->Resize(4);
	//va3d->SetPrimitiveType(PrimitiveType::TriangleFan);
	//
	//(*va3d)[0].position = { -1.f, -1.f, -1.f };
	//(*va3d)[1].position = { -1.f, -1.f, 1.f };
	//(*va3d)[2].position = { -1.f, 1.f, 1.f };
	//(*va3d)[3].position = { -1.f, 1.f, -1.f };
	//(*va3d)[4].position = { 1.f, 1.f, 1.f };

	//(*va3d)[5].position = { 1.f, 1.f, 1.f };
	//(*va3d)[6].position = { -1.f, 1.f, 1.f };
	//(*va3d)[7].position = { -1.f, -1.f, 1.f };
	//(*va3d)[8].position = { 1.f, -1.f, 1.f };
	//(*va3d)[9].position = { 1.f, 1.f, 1.f };
	//
	//(*va3d)[10].position = { 1.f, -1.f, -1.f };
	//(*va3d)[11].position = { 1.f, -1.f, 1.f };
	//(*va3d)[12].position = { 1.f, 1.f, 1.f };
	//(*va3d)[13].position = { 1.f, 1.f, -1.f };
	//(*va3d)[14].position = { 1.f, -1.f, -1.f };
	//
	//(*va3d)[15].position = { 1.f, 1.f, -1.f };
	//(*va3d)[16].position = { -1.f, 1.f, -1.f };
	//(*va3d)[17].position = { -1.f, -1.f, -1.f };
	//(*va3d)[18].position = { 1.f, -1.f, -1.f };
	//(*va3d)[19].position = { 1.f, 1.f, -1.f };

	//for (size_t i = 0; i < va3d->Size(); i++)
	//{
	//	(*va3d)[i].r = 1.f;
	//	(*va3d)[i].g = 0.f;
	//	(*va3d)[i].b = 0.f;
	//}
	//
	//rs.scale = Vector3(100.f);
	//va3d->Update();
}

void Test::OnEditable(EditData)
{
	//rs.worldPosition = GetGameObject()->transform->GetGlobalPosition3D();
}

void Test::OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&)
{
	//rs.shader = shader;
}

CLASSREGISTER1CPP(Test)
PATHFORCOMPONENT("3D/")
DEFINEVAR(shader)
CLASSREGISTER2CPP