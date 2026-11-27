#pragma once

#include "engine/buffers.hpp"
#include "engine/shader.hpp"

#include <optional>

class mesh
{
public:

    mesh(std::vector<vertex>& vertices, std::vector<unsigned int>& indices);

    void init();

    void draw(shader& s);

    ~mesh();

private:

    std::vector<vertex> vertices;
    std::vector<unsigned int> indices;

    // buffers
    VAO vao;
    VBO vbo;
    EBO ebo;

    int indexCount;
};