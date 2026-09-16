#pragma once

#include "../utils.hpp"

class input
{
public:

    void process(GLFWwindow* window);

    bool isKeyPressed(int key);
    bool isMouseButtonPressed(int button);

    glm::vec2 getMouseOffset();
    void resetMouseOffset();

private:

    GLFWwindow* window;
    glm::vec2 lastMousePos;

};