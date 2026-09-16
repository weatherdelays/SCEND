#pragma once

#include "shader.hpp"
#include "input.hpp"

class camera
{
public:

    camera(GLFWwindow* window, shader& shader);

    void init(glm::vec3 position, int screenX, int screenY);

    void update();

    float deltaTime = 0.0f;

private:

    glm::vec3 upAxis = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 frontAxis = glm::vec3(0.0f, 0.0f, -1.0f);

    int x, y; // screen dimensions

    float camSens = 0.1f;

    bool initPress = true;

    float yaw   = -90.0f;
    float pitch =   0.0f;

    float fov = 90.0f;
    float aspect = static_cast<float>(x) / static_cast<float>(y);
    float nearPlane = 0.01f;
    float farPlane = 10000.0f;

    GLFWwindow* w;
    shader& s;
    input inpt;

    glm::vec3 pos;

    glm::vec3 target;
    glm::vec3 direction;

    glm::vec3 right;
    glm::vec3 up;

    glm::mat4 projection;
    glm::mat4 view;

    float currentFrame = 0.0f;
    float lastFrame = 0.0f;
};