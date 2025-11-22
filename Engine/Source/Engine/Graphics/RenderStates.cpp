#include <Engine/Graphics/RenderStates.hpp>
#include <Engine/Graphics/Shader.hpp>
#include <Engine/Graphics/Texture.hpp>




const std::shared_ptr<Shader>& RenderStates::GetDefaultShader()
{
    static const char* vertex = R"(
#version 450 core

layout (location = 4) in vec2 v_position;
layout (location = 1) in vec2 v_texCoord;
layout (location = 2) in vec4 v_color;

out vec4 a_color;
out vec2 a_texCoord;

uniform mat4 u_model;
uniform mat4 u_projview;

void main() {
    a_color = v_color;
    a_texCoord = v_texCoord;
    gl_Position = u_projview * u_model * vec4(v_position, 0.0, 1.0);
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

uniform mat4 u_model;
uniform mat4 u_projview;

void main() {
    a_color = v_color;
    a_texCoord = v_texCoord;
    gl_Position = u_projview * u_model * vec4(v_position, 1.0);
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

/*
#version 450 core

layout (location = 0) in vec3 v_position;

uniform mat4 u_model;
uniform mat4 u_projview;
uniform float u_scale;

void main()
{
    mat4 scaledModel = u_model;
    scaledModel[0][0] *= u_scale;
    scaledModel[1][1] *= u_scale;
    scaledModel[2][2] *= u_scale;
    gl_Position = u_projview * scaledModel * vec4(v_position, 1.0);
}


#version 450 core

out vec4 FragColor;

uniform vec4 u_outlineColor;

void main() {
    FragColor = u_outlineColor;
}
*/

const std::shared_ptr<Shader>& RenderStates::GetDefaultOutlineShader3D()
{
    static const char* vertex = R"(
#version 460 core
layout(location = 0) in vec3 inPos;
layout(location = 3) in vec3 inNormal;

layout(std140, binding = 0) uniform Camera {
    mat4 view;
    mat4 proj;
};

uniform mat4 u_model;
uniform float uOutlineWidth = 2.0; // в view-space единицах

void main() {
    // model->view
    mat4 modelView = view * u_model;
    vec3 posView = (modelView * vec4(inPos, 1.0)).xyz;
    vec3 nView = normalize(mat3(transpose(inverse(modelView))) * inNormal);

    // Экструзия вдоль нормали в view-space
    vec3 extruded = posView + nView * uOutlineWidth;

    gl_Position = proj * vec4(extruded, 1.0);
}

)";

    static const char* fragment = R"(
#version 460 core
out vec4 FragColor;
uniform vec4 uOutlineColor = vec3(1.0, 1.0, 0.0, 1.0);

void main() {
    FragColor = uOutlineColor;
}

)";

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
