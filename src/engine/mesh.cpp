#include "mesh.hpp"

mesh::mesh(std::vector<float> vertices, std::vector<unsigned int> indices)
{
    vao.init();
    vbo.init(vertices, vertices.size() * sizeof(float));
    ebo.init(indices, indices.size() * sizeof(unsigned int));

    vao.setAttrib(0, 3, 9 * sizeof(float), (void*)0);
    vao.setAttrib(1, 4, 9 * sizeof(float), (void*)(3 * sizeof(float)));
    vao.setAttrib(2, 2, 9 * sizeof(float), (void*)(7 * sizeof(float)));

    indexCount = indices.size();
}

void mesh::draw(shader& s)
{
    s.use();
    vao.bind();

    glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
}
