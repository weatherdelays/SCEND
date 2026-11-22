#pragma once

#include "utils.hpp"

struct vertex
{
    glm::vec3 position;
    glm::vec4 color;
    glm::vec2 texCoords;
};

class EBO
{
public:
    
    void init(std::vector<unsigned int>& indices, size_t size);

    unsigned int ID = 0;

    void bind();
    void unbind();

    void cleanup();
};

//////////////////////////////////////////

class VBO
{
public:

    void init(std::vector<vertex>& vertices, size_t size);

    unsigned int ID = 0;

    void bind();
    void unbind();

    void cleanup();
};

//////////////////////////////////////////

class VAO
{
public:

    void init();

    unsigned int ID = 0;

    void bind();
    void unbind();

    void setAttrib(int index, int size, GLsizei stride, const void* offset);

    void cleanup();
};