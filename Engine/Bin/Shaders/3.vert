#version 330 core

layout(location = 0) in vec3 position; // Входная позиция вершин
layout(location = 1) in vec3 normal;   // Входные нормали (необязательно для каркаса)
layout(location = 2) in vec2 texCoords; // Входные текстурные координаты (если нужны)

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(position, 1.0);
}
