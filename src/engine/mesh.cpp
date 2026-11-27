#include "engine/mesh.hpp"

mesh::mesh(std::vector<vertex>& vertices, std::vector<unsigned int>& indices)
{
    this->vertices = vertices;
    this->indices = indices;
}

void mesh::init()
{
    // buffer init
    vao.init();
    vbo.init(vertices, vertices.size() * sizeof(vertex));
    ebo.init(indices, indices.size() * sizeof(unsigned int));

    vao.setAttrib(0, 3, sizeof(vertex), (void*)offsetof(vertex, position));
    vao.setAttrib(1, 4, sizeof(vertex), (void*)offsetof(vertex, color));
    vao.setAttrib(2, 2, sizeof(vertex), (void*)offsetof(vertex, texCoords));

    indexCount = indices.size();
}

void mesh::draw(shader& s)
{
    s.use();
    vao.bind();

    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
}

mesh::~mesh()
{
    // buffer cleanup
    vao.cleanup();
    vbo.cleanup();
    ebo.cleanup();
}
