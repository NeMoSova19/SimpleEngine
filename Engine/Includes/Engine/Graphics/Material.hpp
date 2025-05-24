#pragma once
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Texture.hpp>
#include <Engine/Core/Component.hpp>

struct Material : public FileObject, public Component
{
	std::shared_ptr<Shader> shader;
	std::shared_ptr<GPUTexture> texture;

	void Bind();

	static std::shared_ptr<Shader> Create();

private:
	Material() = default;

	void LoadFromFile() override;
	void SaveToFile(std::ofstream&) override;


	CLASSREGISTER1(Material)
	DEFINEVAR(Material, shader)
	DEFINEVAR(Material, texture)
	CLASSREGISTER2(Material)
};

