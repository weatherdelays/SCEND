#pragma once

#include "engine/mesh.hpp"
#include "engine/texture.hpp"

#include "assimp/Importer.hpp"
#include "assimp/postprocess.h"
#include "assimp/scene.h"

class model
{
public:

    // for pre-loaded models
    model
    (
        std::string name,
        std::vector<vertex>& vertices,
        std::vector<unsigned int>& indices,
        std::string texturePath,
        glm::vec3 position,
        glm::vec3 rotation,
        glm::vec3 scale
    );

    // for loading models
    model
    (
        std::string name,
        std::string modelPath,
        std::string texturePath,
        glm::vec3 position,
        glm::vec3 rotation,
        glm::vec3 scale
    );

    std::string name;
    glm::vec3   position;
    glm::vec3   rotation;
    glm::vec3   scale;

    void draw(shader& s);

private:

    std::vector<mesh> loadModel(std::string path);

    std::vector<mesh> meshes;
    std::vector<texture> textures;

};