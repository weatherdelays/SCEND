#include "model.hpp"

model::model
(
    std::string name,
    std::vector<float> vertices,
    std::vector<unsigned int> indices,
    const char* texturePath,
    glm::vec3 position,
    glm::vec3 rotation,
    glm::vec3 scale
)
{
    this->name = name;
    pos = position;
    rot = rotation;
    this->scale = scale;

    meshes.push_back(mesh(vertices, indices));
    textures.push_back(texture(texturePath, 0));
}

model::model
(
    std::string name,
    const char *modelPath,
    const char *texturePath,
    glm::vec3 position,
    glm::vec3 rotation,
    glm::vec3 scale
)
{
    // load models here
}

void model::draw(shader& s)
{
    glm::mat4 modelMatrix = glm::mat4(1.0f);
    modelMatrix = glm::translate(modelMatrix, pos);
    modelMatrix = glm::rotate(modelMatrix, glm::radians(rot.x), glm::vec3(1.0f, 0.0f, 0.0f));
    modelMatrix = glm::rotate(modelMatrix, glm::radians(rot.y), glm::vec3(0.0f, 1.0f, 0.0f));
    modelMatrix = glm::rotate(modelMatrix, glm::radians(rot.z), glm::vec3(0.0f, 0.0f, 1.0f));
    modelMatrix = glm::scale(modelMatrix, scale);

    s.setMat4("model", modelMatrix);

    // this will iterate with the meshes once model loading is added
    textures[0].bind();
    s.setInt("tex0", 0);

    for(mesh& m : meshes)
    {
        m.draw(s);
    }
}
