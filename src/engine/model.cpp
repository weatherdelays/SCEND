#include "engine/model.hpp"

model::model
(
    std::string name,
    objectType type,
    std::vector<vertex>& vertices,
    std::vector<unsigned int>& indices,
    std::string texturePath,
    glm::vec3 position,
    glm::vec3 rotation,
    glm::vec3 scale
)
{
    this->name = name;
    this->position = position;
    this->rotation = rotation;
    this->scale = scale;

    this->type = type;

    meshes.push_back(mesh(vertices, indices));
    textures.push_back(texture(texturePath, 0));
}

model::model
(
    std::string name,
    objectType type,
    std::string modelPath,
    std::string texturePath,
    glm::vec3 position,
    glm::vec3 rotation,
    glm::vec3 scale
)
{
    this->name = name;
    this->position = position;
    this->rotation = rotation;
    this->scale = scale;

    this->type = type;

    meshes = loadModel(modelPath);
    textures.push_back(texture(texturePath, 0));
}

void model::draw(shader& s)
{
    glm::mat4 modelMatrix = glm::mat4(1.0f);
    modelMatrix = glm::translate(modelMatrix, position);
    modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    modelMatrix = glm::rotate(modelMatrix, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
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

void model::regenerateModel(std::vector<vertex>& vertices, std::vector<unsigned int>& indices, std::string texturePath)
{
    meshes.clear();
    meshes.shrink_to_fit();

    // clear and update textures here

    meshes.push_back(mesh(vertices, indices));
}

void model::regenerateModel(std::string modelPath, std::string texturePath)
{
    meshes.clear();
    meshes.shrink_to_fit();

    // clear and update textures here

    meshes = loadModel(modelPath);
}

std::vector<mesh> model::loadModel(std::string path)
{
    std::vector<mesh> ms;

    std::string rootPath = "../../" + path;

    Assimp::Importer importer;

    const aiScene* scene = importer.ReadFile(rootPath, aiProcess_Triangulate | aiProcess_FlipUVs);

    std::vector<vertex> verts;
    std::vector<unsigned int> inds;

    for (unsigned int m = 0; m < scene->mNumMeshes; ++m)
    {
        aiMesh* aimesh = scene->mMeshes[m];
        unsigned int offset = verts.size();

        for (unsigned int i = 0; i < aimesh->mNumVertices; ++i)
        {
            vertex vert;

            vert.position = 
            {
                aimesh->mVertices[i].x,
                aimesh->mVertices[i].y,
                aimesh->mVertices[i].z
            };

            // Color (use white if the model has no vertex colors)
            vert.color = { 1.0f, 1.0f, 1.0f, 1.0f };

            if (aimesh->HasVertexColors(0))
            {
                aiColor4D c = aimesh->mColors[0][i];
                vert.color = { c.r, c.g, c.b, c.a };
            }

            // Texture coordinates (use zero if missing)
            vert.texCoords = { 0.0f, 0.0f };

            if (aimesh->HasTextureCoords(0))
            {
                vert.texCoords =
                {
                    aimesh->mTextureCoords[0][i].x,
                    aimesh->mTextureCoords[0][i].y
                };
            }

            verts.push_back(vert);
        }

        for (unsigned int i = 0; i < aimesh->mNumFaces; ++i)
        {
            const aiFace& face = aimesh->mFaces[i];

            for (unsigned int j = 0; j < face.mNumIndices; ++j)
                inds.push_back(face.mIndices[j] + offset);
        }

        ms.push_back(mesh(verts, inds));
    }

    return ms;
}
