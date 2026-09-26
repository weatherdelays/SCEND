#pragma once

#include "../utils.hpp"

class terrain
{
public:

    void generate(int resX, int resY, float vertDistance, float heightScale, float noiseScale, int seed);

    std::vector<float> vertices;
    std::vector<unsigned int> indices;

private:

    int resolutionX = 0;
    int resolutionY = 0;

};