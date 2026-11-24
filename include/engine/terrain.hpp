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

    terrain
    (
        std::string name,
        terrainParams params,
        std::string texturePath,
        glm::vec3 position,
        glm::vec3 rotation,
        glm::vec3 scale
    );

    void generate(terrainParams params);

    void draw(shader& s);

    void updateTexture(std::string path);

    universalProperties props;

    terrainParams currentParams;
    
    std::string selectedTexture;

private:

    bool init = true;

    std::optional<mesh> m;
    std::optional<texture> t;

};