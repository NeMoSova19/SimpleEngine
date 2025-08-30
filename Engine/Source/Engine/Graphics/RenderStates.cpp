#include <Engine/Graphics/RenderStates.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Texture.hpp>




const std::shared_ptr<Shader>& RenderStates::GetDefaultShader()
{
    static const char* vertex = R"(
#version 450 core

layout (location = 0) in vec2 v_position;
layout (location = 1) in vec2 v_texCoord;
layout (location = 2) in vec4 v_color;

out vec4 a_color;
out vec2 a_texCoord;

uniform mat4 model;
uniform mat4 projview;

void main() {
    a_color = v_color;
    a_texCoord = v_texCoord;
    gl_Position = projview * model * vec4(v_position, 0.0, 1.0);
})";

    static const char* fragment = R"(
#version 450 core

in vec4 a_color;
in vec2 a_texCoord;
out vec4 FragColor;

uniform sampler2D u_texture0;

void main() {
    FragColor = a_color * texture(u_texture0, a_texCoord);
})";

    static std::shared_ptr<Shader> defaultShader = Shader::LoadShaderFromText(vertex, fragment);

    return defaultShader;
}

const std::shared_ptr<Shader>& RenderStates::GetDefaultShader3D()
{
    static const char* vertex = R"(
#version 450 core

layout (location = 0) in vec3 v_position;
layout (location = 1) in vec2 v_texCoord;
layout (location = 2) in vec4 v_color;

out vec4 a_color;
out vec2 a_texCoord;

uniform mat4 model;
uniform mat4 projview;

void main() {
    a_color = v_color;
    a_texCoord = v_texCoord;
    gl_Position = projview * model * vec4(v_position, 1.0);
})";

    static const char* fragment = R"(
#version 450 core

in vec4 a_color;
in vec2 a_texCoord;
out vec4 FragColor;

uniform sampler2D u_texture0;

void main() {
    FragColor = a_color * texture(u_texture0, a_texCoord);
})";

    static std::shared_ptr<Shader> defaultShader = Shader::LoadShaderFromText(vertex, fragment);

    return defaultShader;
}

const std::shared_ptr<RenderSource>& RenderStates::GetDefaultTexture()
{
    static std::shared_ptr<RenderSource> defaultTexture = GPUTexture::LoadEmpty();

    return defaultTexture;
}

RenderStates::RenderStates(std::shared_ptr<Shader> sh) :
    shader(sh)
{}

RenderStates::RenderStates(std::shared_ptr<RenderSource> tex) :
    texture(tex)
{}

RenderStates::RenderStates(std::shared_ptr<Shader> sh, std::shared_ptr<RenderSource> tex) :
    shader(sh), texture(tex)
{}
