#include "engine/terrain.hpp"

terrain::terrain
(
    std::string name,
    terrainParams params,
    std::string texturePath,
    glm::vec3 position,
    glm::vec3 rotation,
    glm::vec3 scale
)
{
    // set properties
    props.type = TERRAIN;
    props.name = name;
    props.position = position;
    props.rotation = rotation;
    props.scale = scale;

    currentParams = params;
    
    // add "../../" so the root directory is the project directory
    selectedTexture = "../../" + texturePath;

    t.emplace(texturePath, 0);
    generate(params);
}

void terrain::generate(terrainParams params)
{
    init = true;
    
    std::vector<vertex> vertices;
    std::vector<unsigned int> indices;

    // create vertices and indices
    for(int i = 0; i < params.resY; i++)
    {
        for(int j = 0; j < params.resX; j++)
        {
            // VERTICES //

            vertex vert;

            // position
            glm::vec2 noisePos = glm::vec2(j * params.vertDistance, i * params.vertDistance) * params.noiseScale;
            float height = (glm::perlin(noisePos) * 0.5f + 0.5f) * params.heightScale;

            vert.position.x = j * params.vertDistance;
            vert.position.y = height;
            vert.position.z = i * params.vertDistance;

            // color
            vert.color = glm::vec4(1.0f);

            // tex coords
            vert.texCoords.s = (float)j / (float)params.resX;
            vert.texCoords.t = (((float)i / (float)params.resY) * -1) + 1;

            vertices.push_back(vert);

            // INDICES //

            if (i < params.resY - 1 && j < params.resX - 1)
            {
                unsigned int topLeft = i * params.resX + j;
                unsigned int topRight = topLeft + 1;
                unsigned int bottomLeft = topLeft + params.resX;
                unsigned int bottomRight = bottomLeft + 1;

                // first triangle
                indices.push_back(topLeft);
                indices.push_back(bottomLeft);
                indices.push_back(topRight);

                // second triangle
                indices.push_back(topRight);
                indices.push_back(bottomLeft);
                indices.push_back(bottomRight);
            }
        }
    }

    m.emplace(vertices, indices);
}

void terrain::draw(shader &s)
{
    // initialize mesh if not already
    if(init)
    {
        init = false;
        m->init();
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

    m->draw(s);
}

void terrain::updateTexture(std::string path) { t.emplace(path, 0); }