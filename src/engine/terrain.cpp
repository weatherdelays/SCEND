#include "terrain.hpp"

void terrain::generate(int resX, int resY, float vertDistance, float heightScale, float noiseScale, int seed)
{
    resolutionX = resX;
    resolutionY = resY;

    vertices.clear();
    indices.clear();

    // create vertices
    for(int i = 0; i < resolutionY; i++)
    {
        for(int j = 0; j < resolutionX; j++)
        {
            // position
            float height = (glm::perlin(glm::vec2(j * vertDistance, i * vertDistance) * noiseScale) * 0.5f + 0.5f) * heightScale;
            
            vertices.push_back(j * vertDistance);
            vertices.push_back(height);
            vertices.push_back(i * vertDistance);

            // color
            vertices.push_back(height / 5);
            vertices.push_back(0.0f);
            vertices.push_back(height / 2);
            vertices.push_back(1.0f);

            // tex coords
            vertices.push_back((float)j / (float)resolutionX);
            vertices.push_back((((float)i / (float)resolutionY) * -1) + 1);
        }
    }

    // create indices
    for (int i = 0; i < resolutionY - 1; ++i)
    {
        for (int j = 0; j < resolutionX - 1; ++j)
        {
            unsigned int topLeft = i * resolutionX + j;
            unsigned int topRight = topLeft + 1;
            unsigned int bottomLeft = topLeft + resolutionX;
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
