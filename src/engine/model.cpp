#include "engine/model.hpp"

model::model
(
    std::string name,
    std::string modelPath,
    std::string texturePath,
    glm::vec3 position,
    glm::vec3 rotation,
    glm::vec3 scale
)
{
    // set properties
    props.type = MODEL;
    props.name = name;
    props.position = position;
    props.rotation = rotation;
    props.scale = scale;

    // add "../../" so the root directory is the project directory
    selectedModel = "../../" + modelPath;
    selectedTexture = "../../" + texturePath;

    loadNew(modelPath, texturePath);
}

void model::draw(shader& s)
{
    // initilize the meshes if they havent been already
    if(init)
    {
        init = false;
        for(mesh& m : meshes)
        {
            m.init();
        }
    }

    // create and transform model matrix
    glm::mat4 modelMatrix = glm::mat4(1.0f);
    modelMatrix = glm::translate(modelMatrix, props.position);
    modelMatrix = glm::rotate(modelMatrix, glm::radians(props.rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    modelMatrix = glm::rotate(modelMatrix, glm::radians(props.rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    modelMatrix = glm::rotate(modelMatrix, glm::radians(props.rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    modelMatrix = glm::scale(modelMatrix, props.scale);

    s.setMat4("model", modelMatrix);

    t->bind();
    s.setInt("tex0", 0);

    for(mesh& m : meshes)
    {
        m.draw(s);
    }
}

void model::loadNew(std::string modelPath, std::string texturePath)
{
    // type "N/A" to prevent loading unnecessary stuff

    if(modelPath != "N/A")
    {
        init = true;
        meshes = loadModel(modelPath);
    }

    if(texturePath != "N/A")
    {
        t.emplace(texturePath, 0);
    }
}

std::vector<mesh> model::loadModel(std::string path)
{
    // yeah... I'll let this explain itself :P

    std::vector<mesh> ms;

    std::string rootPath = "../../" + path;

    std::cout << "loading model at path: " << rootPath << std::endl;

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

            // color (use white if the model has no vertex colors)
            vert.color = { 1.0f, 1.0f, 1.0f, 1.0f };

            if (aimesh->HasVertexColors(0))
            {
                aiColor4D c = aimesh->mColors[0][i];
                vert.color = { c.r, c.g, c.b, c.a };
            }

            // texture coordinates (use zero if missing)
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
