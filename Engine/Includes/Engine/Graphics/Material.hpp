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

	std::unordered_map<std::string, std::pair<GLenum, Type>> uniforms;
	Shader* last_shader{ nullptr };

	static void inspectorViewPtr(Type& var, std::string name, size_t id);

private: static inline struct _ {
	_() {
		auto type = StaticClassInfo::RegisterType<Material>(L"Engine\\Includes\\Engine\\Graphics\\Material.hpp");
		type->inspectorViewPtr = inspectorViewPtr;
	CLASSREGISTER2(Material)
};

