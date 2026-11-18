#version 460 core

out vec4 color;

in vec3 vPos;
in vec4 vColor;
in vec2 vTexCoords;

uniform sampler2D tex0;

uniform float time;
uniform float selectTime;

uniform bool isSelected;

void main()
{   
    float cosine = (cos((time - selectTime) * 5.0f) + 1.0f) / 2.0f;

    if(isSelected)
    {
        color = texture(tex0, vTexCoords) * vColor * vec4(cosine, 1.0f, cosine, 1.0f);
    }
    else
    {
        color = texture(tex0, vTexCoords) * vColor;
    }
}