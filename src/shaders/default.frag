#version 460 core

out vec4 color;

in vec4 vColor;
in vec2 vTexCoords;

uniform sampler2D tex0;

void main()
{
    color = texture(tex0, vTexCoords) * vColor;
}