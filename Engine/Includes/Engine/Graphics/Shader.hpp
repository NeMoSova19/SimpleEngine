#pragma once
#include <memory>
#include <filesystem>
#include <glm/fwd.hpp>

namespace fs = std::filesystem;

struct Shader
{
	Shader(unsigned int id);
	~Shader();

	void Use();
	void UniformMatrix(std::string name, glm::mat4 matrix);
	void UniformBool(std::string name, bool b);
	void UniformVec4(std::string name, glm::vec4 const& v);

private:
	unsigned int id;
};


extern std::shared_ptr<Shader> LoadShaderFromFile(fs::path vertexFile, fs::path fragmentFile);
extern std::shared_ptr<Shader> LoadShaderFromText(std::string vertexText, std::string fragmentText);