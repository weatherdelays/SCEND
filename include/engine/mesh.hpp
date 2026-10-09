#pragma once

#include "engine/buffers.hpp"
#include "engine/shader.hpp"

class mesh
{
public:

    mesh(std::vector<vertex> vertices, std::vector<unsigned int> indices);

    void draw(shader& s);

private:

    VAO vao;
    VBO vbo;
    EBO ebo;

    int indexCount;
};