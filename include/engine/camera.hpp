#pragma once

#include "engine/input.hpp"
#include "engine/shader.hpp"
#include "engine/window.hpp"

class camera
{
public:

    void init(glm::vec3 position, int screenX, int screenY);

    void update(window& wndw, shader& s, input& i);

    float deltaTime = 0.0f;

private:

    glm::vec3 upAxis = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 frontAxis = glm::vec3(0.0f, 0.0f, -1.0f);

    int x, y; // screen dimensions

    float camSens = 0.1f;

    // camera rotation
    float yaw   = -90.0f;
    float pitch =   0.0f;

    // camera properties
    float fov = 90.0f;
    float aspect = 1.0f;
    float nearPlane = 0.01f;
    float farPlane = 10000.0f;

    glm::vec3 pos;

    glm::vec3 target;
    glm::vec3 direction;

    glm::vec3 right;
    glm::vec3 up;

    // camera matrices
    glm::mat4 projection;
    glm::mat4 view;

    // used for delta calculation
    float currentFrame = 0.0f;
    float lastFrame = 0.0f;
};