#pragma once

#include "model.hpp"

#include "../utils.hpp"

class terrain
{
public:

    terrain();

    void generate(int resX, int resY, float vertDistance, float heightScale, float noiseScale);

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

    void draw(shader& s);

private:

    int resolutionX = 0;
    int resolutionY = 0;

    std::unique_ptr<model> terrainModel;

};