#pragma once

#include "engine/model.hpp"

#include "utils.hpp"

struct terrainParams
{
    int resX;
    int resY;
    float vertDistance;
    float heightScale;
    float noiseScale;
};


class terrain
{
public:

    void generate(terrainParams params);

    void cleanup();

    std::vector<vertex> getVertices();
    std::vector<unsigned int> getIndices();

private:
    
    std::vector<vertex> vertices;
    std::vector<unsigned int> indices;

};