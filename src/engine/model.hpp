#pragma once

#include "mesh.hpp"
#include "texture.hpp"

class model
{
public:

    // for pre-loaded models (temporary solution until I get model loading done)
    model
    (
        std::string name,
        std::vector<float> vertices,
        std::vector<unsigned int> indices,
        const char* texturePath,
        glm::vec3 position,
        glm::vec3 rotation,
        glm::vec3 scale
    );

    // for loading models
    model
    (
        std::string name,
        const char* modelPath,
        const char* texturePath,
        glm::vec3 position,
        glm::vec3 rotation,
        glm::vec3 scale
    );

    std::string name;

    glm::vec3 pos;
    glm::vec3 rot;
    glm::vec3 scale;

    void draw(shader& s);

private:

    std::vector<mesh> meshes;
    std::vector<texture> textures;

};