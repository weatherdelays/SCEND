#include "engine/terrain.hpp"

void terrain::generate(terrainParams params)
{
    terrainModel = nullptr;

    vertices.clear();
    indices.clear();

    // create vertices and indices
    for(int i = 0; i < params.resY; i++)
    {
        for(int j = 0; j < params.resX; j++)
        {
            // vertices
            vertex vert;

            // position
            glm::vec2 noisePos = glm::vec2(j * params.vertDistance, i * params.vertDistance) * params.noiseScale;
            float height = (glm::perlin(noisePos) * 0.5f + 0.5f) * params.heightScale;

            vert.position.x = j * params.vertDistance;
            vert.position.y = height;
            vert.position.z = i * params.vertDistance;

            // color
            vert.color = glm::vec4(1.0f);

            // tex coords
            vert.texCoords.s = (float)j / (float)params.resX;
            vert.texCoords.t = (((float)i / (float)params.resY) * -1) + 1;

            vertices.push_back(vert);

            // indices
            if (i < params.resY - 1 && j < params.resX - 1)
            {
                unsigned int topLeft = i * params.resX + j;
                unsigned int topRight = topLeft + 1;
                unsigned int bottomLeft = topLeft + params.resX;
                unsigned int bottomRight = bottomLeft + 1;

                // first triangle
                indices.push_back(topLeft);
                indices.push_back(bottomLeft);
                indices.push_back(topRight);

                // second triangle
                indices.push_back(topRight);
                indices.push_back(bottomLeft);
                indices.push_back(bottomRight);
            }
        }
    }

    // create the model for rendering
    terrainModel = std::make_unique<model>
    (
        "terrain",
        vertices,
        indices,
        "assets/textures/panting.png",
        glm::vec3(0.0f),
        glm::vec3(0.0f),
        glm::vec3(1.0f)
    );
}

void terrain::draw(shader &s) { terrainModel->draw(s); }
