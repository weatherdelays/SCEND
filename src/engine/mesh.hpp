#pragma once

#include "buffers.hpp"
#include "shader.hpp"

class mesh
{
public:

    mesh(std::vector<float> vertices, std::vector<unsigned int> indices);

    void draw(shader& s);

private:

    VAO vao;
    VBO vbo;
    EBO ebo;

    int indexCount;
};