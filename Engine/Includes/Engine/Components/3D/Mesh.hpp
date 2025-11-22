#pragma once
#include <Engine/Core/Component.hpp>
#include <Engine/Events/IEventOnEditable.hpp>

class ENGINE_API RawModel : public FileObject
{
public:
	RawModel(RawModel const&) = delete;
	~RawModel() = default;

	static std::shared_ptr<RawModel> Create() { return std::shared_ptr<RawModel>(new RawModel); }

protected:
	RawModel() = default;

	void LoadFromFile() override {}
	void SaveToFile() override {}

	static void inspectorViewPtr(Type& var, std::string name, size_t id);

	CLASSREGISTER1(RawModel)
		type->inspectorViewPtr = inspectorViewPtr;
	CLASSREGISTER2
};

struct ENGINE_API Mesh : public virtual GraphicComponent, public ITransformEditableHandler
{
	void Awake() override;

	void OnEditable(EditData) override;

	void OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&) override;

	std::shared_ptr<Shader> shader;
	std::shared_ptr<RawModel> model;
	std::shared_ptr<GPUTexture> texture;
	std::shared_ptr<GPUTexture> normalMap;
	std::shared_ptr<GPUTexture> roughnessMap;
	std::shared_ptr<GPUTexture> metallicMap;
	std::shared_ptr<GPUTexture> aoMap;

private:
	void* model_ptr{ nullptr };

	void Load();
	bool needUpdate{ false };

	CLASSREGISTER1HPP(Mesh)
	CLASSREGISTER2HPP
};


//struct MeshAdvanced : public virtual GraphicComponent, public ITransformEditableHandler
//{
//	void Awake() override;
//
//	void OnEditable(EditData) override;
//
//	void OnDrawAdvanced(std::shared_ptr<VertexAdvanced>&, RenderStates&) override;
//
//	std::shared_ptr<Shader> shader;
//	std::shared_ptr<RawModel> model;
//	std::shared_ptr<GPUTexture> texture;
//	std::shared_ptr<GPUTexture> normalMap;
//	std::shared_ptr<GPUTexture> roughnessMap;
//	std::shared_ptr<GPUTexture> metallicMap;
//	std::shared_ptr<GPUTexture> aoMap;
//
//private:
//	void* model_ptr{ nullptr };
//
//	void Load();
//	//fs::path pathToMesh{"Assets\\Meshes\\Monkey.obj"};
//	//fs::path pathToMesh{"Assets\\Meshes\\Test.obj"};
//	//fs::path pathToMesh{"Assets\\Meshes\\Utena.obj"};
//	//bool needUpdate{ false };
//
//	CLASSREGISTER1(MeshAdvanced)
//		PATHFORCOMPONENT("3D/")
//		DEFINEVAR(shader)
//		DEFINEVAR(model)
//		DEFINEVAR(texture)
//		DEFINEVAR(normalMap)
//		DEFINEVAR(roughnessMap)
//		DEFINEVAR(metallicMap)
//		DEFINEVAR(aoMap)
//		CLASSREGISTER2
//};