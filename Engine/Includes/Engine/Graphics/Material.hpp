#pragma once
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Core/Component.hpp>

struct Material : public FileObject
{
	std::shared_ptr<Shader> shader;
	std::shared_ptr<GPUTexture> texture;

	void Bind();

	static std::shared_ptr<Material> Create();

private:
	Material() = default;

	void LoadFromFile() override;
	void SaveToFile() override;

	static void inspectorViewPtr(Type& var, std::string name, size_t id);

	CLASSREGISTER1(Material)
		type->inspectorViewPtr = inspectorViewPtr;
	CLASSREGISTER2(Material)
};

