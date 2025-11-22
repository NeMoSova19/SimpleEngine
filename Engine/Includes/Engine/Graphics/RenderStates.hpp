#pragma once
#include <Engine/Core/Vector3.hpp>
#include <memory>

struct Shader;
class RenderSource;
//struct Material;

struct ENGINE_API RenderStates {
	Vector3 worldPosition{ 0.f };
	Vector3 rotation{ 0.f };
	Vector3 scale{ 1.f };
	std::shared_ptr<Shader> shader{ nullptr };
	
	std::shared_ptr<RenderSource> texture{ nullptr };
	std::shared_ptr<RenderSource> normal{ nullptr };
	std::shared_ptr<RenderSource> roughness{ nullptr };
	std::shared_ptr<RenderSource> metallic{ nullptr };
	std::shared_ptr<RenderSource> ao{ nullptr };

	//std::shared_ptr<Material> material{ nullptr };

	static const std::shared_ptr<Shader>& GetDefaultShader();
	static const std::shared_ptr<Shader>& GetDefaultShader3D();
	static const std::shared_ptr<Shader>& GetDefaultOutlineShader3D();
	static const std::shared_ptr<RenderSource>& GetDefaultTexture();

	RenderStates() = default;
	RenderStates(std::shared_ptr<Shader> sh);
	RenderStates(std::shared_ptr<RenderSource> tex);
	RenderStates(std::shared_ptr<Shader> sh, std::shared_ptr<RenderSource> tex);
};