#pragma once
#include <memory>

struct Shader;
class RenderSource;

struct RenderStates {
	std::shared_ptr<Shader> shader{ nullptr };
	std::shared_ptr<RenderSource> texture{ nullptr };

	static RenderStates Default;

	static const char* defaultVertexShaderSource2d;
	static const char* defaultFragmentShaderSource;

	RenderStates() = default;
	RenderStates(std::shared_ptr<Shader> sh);
	RenderStates(std::shared_ptr<RenderSource> tex);
	RenderStates(std::shared_ptr<Shader> sh, std::shared_ptr<RenderSource> tex);
};