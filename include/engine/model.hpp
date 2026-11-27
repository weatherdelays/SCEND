#pragma once

#include "engine/mesh.hpp"
#include "engine/texture.hpp"

#include "assimp/Importer.hpp"
#include "assimp/postprocess.h"
#include "assimp/scene.h"

enum objectTypes
{
    MODEL = 0,
    TERRAIN = 1,
};

// properties that exist for every object
struct universalProperties
{
    objectTypes type;
    std::string name;
    glm::vec3   position;
    glm::vec3   rotation;
    glm::vec3   scale;
};

class model
{
public:

    model
    (
        std::string name,
        std::string modelPath,
        std::string texturePath,
        glm::vec3 position,
        glm::vec3 rotation,
        glm::vec3 scale
    );

    void draw(shader& s);

    void loadNew(std::string modelPath, std::string texturePath);

    universalProperties props;

    // used for model and texture selection in the properties menu
    std::string selectedModel;
    std::string selectedTexture;

private:

    bool init = true;

    std::vector<mesh> loadModel(std::string path);

    std::vector<mesh> meshes;
    std::optional<texture> t;

};