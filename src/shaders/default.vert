#version 460 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec4 color;
layout (location = 2) in vec2 texCoords;

out vec4 vColor;
out vec2 vTexCoords;

uniform mat4 camera;
uniform mat4 model;

void main()
{
    gl_Position = camera * /* model */ vec4(position, 1.0f);
    
    vColor = color;
    vTexCoords = texCoords;
}