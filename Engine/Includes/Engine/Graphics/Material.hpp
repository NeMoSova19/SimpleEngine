//#pragma once
//#include <Engine/Graphics/Shader.hpp>
//#include <Engine/Graphics/Texture.hpp>
//#include <Engine/Core/Component.hpp>
//
//struct Material : public FileObject
//{
//	std::shared_ptr<Shader> shader;
//	std::shared_ptr<GPUTexture> texture;
//
//	void Bind();
//
//	static std::shared_ptr<Material> Create();
//
//private:
//	Material() = default;
//
//	void LoadFromFile() override;
//	void SaveToFile() override;
//
//	std::unordered_map<std::string, std::pair<GLenum, Type>> uniforms;
//	Shader* last_shader{ nullptr };
//
//	static void inspectorViewPtr(Type& var, std::string name, size_t id);
//
//	CLASSREGISTER1(Material)
//	CLASSREGISTER2
//};
//



#include <memory>
#include <unordered_map>
#include <Engine/Settings.hpp>

enum class BlendMode {
	None,
	Alpha,
	Add,
	Mult,
	Premultiplied,
};

enum class DepthFunc {
	Less,
	LessEqual,
	Equal,
	Gequal ,
	Greater,
	Always,
	Never,
};

enum class CullMode {
	None,
	Back,
	Front,
	FrontAndBack,
};

struct ENGINE_API Material
{
	enum Type : uint8_t {
		None,
		Opaque,
		AlphaTested,
		Skybox,
		Transparent,
		Additive,
		Volumetric,
		Draft,
		UI,
	};

	const bool depthTest;
	const bool depthWrite;
	const BlendMode blendMode;
	const DepthFunc depthFunc;
	const CullMode cullMode;

	static std::unique_ptr<Material>& GetMaterial(Type type)
	{
		return references[type];
	}

private: 
	Material(bool depthTest, bool depthWrite, BlendMode blendMode, DepthFunc depthFunc, CullMode cullMode) :
		depthTest(depthTest),
		depthWrite(depthWrite),
		blendMode(blendMode),
		depthFunc(depthFunc),
		cullMode(cullMode)
	{ }

	static inline std::unordered_map<Type, std::unique_ptr<Material>> references;

	/*
		   название	   |  Depth test  |  Depth write  |    Blend		|	DepthFunc  |  Cull
		Opaque		   |	on		  |		on		  |		off			|	 LEQUAL	   |	Back
		AlphaTested	   |	on		  |		on		  |		off			|	 LEQUAL	   |	Back (None)
		Skybox		   |	on		  |		off		  |		off			|	 LEQUAL	   |	Front
		Transparent	   |	on		  |		off		  |		Alpha		|	 LEQUAL	   |	Back (None)
		Additive	   |	on		  |		off		  |		Add			|	 LEQUAL	   |	None
		Volumetric	   |	on		  |		off		  |		Alpha(Add)	|	 LEQUAL	   |	None
	*/
	static inline struct _ {
		_();
	} __init_class__;
};