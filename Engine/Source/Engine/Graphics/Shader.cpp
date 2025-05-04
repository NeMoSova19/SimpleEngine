#include <Engine/Graphics/Shader.hpp>
#include <GL/glew.h>
#include <GL/wglew.h>
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <iostream>

Shader::Shader(unsigned int id) : id(id) {}

Shader::~Shader()
{
	glDeleteProgram(id);
}

void Shader::Use()
{
	glUseProgram(id);
}

void Shader::UniformMatrix(std::string name, glm::mat4 matrix)
{
    GLuint Loc = glGetUniformLocation(id, name.c_str());
    glUniformMatrix4fv(Loc, 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::UniformBool(std::string name, bool b)
{
    GLuint Loc = glGetUniformLocation(id, name.c_str());
    glUniform1i(Loc, b);
}

void Shader::UniformVec4(std::string name, glm::vec4 const& v)
{
    GLuint Loc = glGetUniformLocation(id, name.c_str());
    glUniform4f(Loc, v.x, v.y, v.z, v.w);
}

std::string ReadTextFromFile(fs::path const& path) {
    std::ifstream file(path);
    
    if (!file.is_open())
        return "";

    std::string allText = std::string(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );

    file.close();

    return allText;
}

std::shared_ptr<Shader> LoadShaderFromFile(fs::path vertexFile, fs::path fragmentFile)
{

    std::string vertexText = ReadTextFromFile(vertexFile);
    std::string fragmentText = ReadTextFromFile(fragmentFile);

    return LoadShaderFromText(vertexText, fragmentText);
}

std::shared_ptr<Shader> LoadShaderFromText(std::string vertexText, std::string fragmentText)
{
    const char* vss = vertexText.c_str();
    const char* fss = fragmentText.c_str();

    int success;
    char infoLog[512];

    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vss, NULL);
    glCompileShader(vertexShader);
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cerr << "Vertex Shader compilation error: " << infoLog << std::endl;
        return nullptr;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fss, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cerr << "Fragment Shader compilation error: " << infoLog << std::endl;

        glDeleteShader(vertexShader);

        return nullptr;
    }

    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cerr << "Shader Program linking error: " << infoLog << std::endl;

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgramsARB(1, &shaderProgram); // ???

        return nullptr;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return std::make_shared<Shader>(shaderProgram);
}
