#pragma once
#include <memory>
#include <filesystem>
#include <glm/fwd.hpp>
#include <GL/glew.h>
#include <Engine/Core/Color.hpp>
#include <ImGUI/ImGUI.hpp>
#include <Engine/Serialization/Serialization.hpp>

namespace fs = std::filesystem;

struct ENGINE_API Shader : public FileObject
{
	struct Uniform {
		std::string name;
		GLsizei length{ 0 };
		GLint size{ 0 };
		GLenum type{ 0 };
		GLint loc{ 0 };
	};

	std::vector<Uniform> uniforms;

	Shader(unsigned int id);
	~Shader();

	uint32_t GetId() const;

	void Use();

	bool HasUniform(std::string const& name) const;

	bool SetUniform(std::string const& name, bool b);
	bool SetUniform(std::string const& name, float b);
	bool SetUniform(std::string const& name, int b);
	bool SetUniform(std::string const& name, unsigned int b);
	bool SetUniform(std::string const& name, double b);
	bool SetUniform(std::string const& name, RGBA rgba);

	bool SetUniform(std::string const& name, glm::vec2 const& v);
	bool SetUniform(std::string const& name, glm::vec3 const& v);
	bool SetUniform(std::string const& name, glm::vec4 const& v);

	bool SetUniform(std::string const& name, glm::mat4 const& matrix);

	static std::shared_ptr<Shader> Create();
	static std::shared_ptr<Shader> LoadShaderFromFile(fs::path glslFile);
	static std::shared_ptr<Shader> LoadShaderFromFile(fs::path vertexFile, fs::path fragmentFile);
	static std::shared_ptr<Shader> LoadShaderFromText(std::string vertexText, std::string fragmentText);

private:
	unsigned int id;

	void GetUniforms(GLuint programID);
	void Recompile();
	void LoadFromFile() override;
	void SaveToFile() override;

	static void inspectorViewPtr(Type& var, std::string name, size_t id);

	CLASSREGISTER1(Shader)
		type->inspectorViewPtr = inspectorViewPtr;
	CLASSREGISTER2
};

