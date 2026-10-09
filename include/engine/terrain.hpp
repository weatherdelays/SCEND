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

    void draw(shader& s);

private:
    
    std::vector<vertex> vertices;
    std::vector<unsigned int> indices;

    std::unique_ptr<model> terrainModel = nullptr;

};