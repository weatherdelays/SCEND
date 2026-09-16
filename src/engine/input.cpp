#include "input.hpp"

void input::process(GLFWwindow* window)
{
    this->window = window;
}

bool input::isKeyPressed(int key)               { return glfwGetKey(window, key); }
bool input::isMouseButtonPressed(int button)    { return glfwGetMouseButton(window, button); }

glm::vec2 input::getMouseOffset()
{
    glm::vec2 offset;

    double xpos;
    double ypos;

    glfwGetCursorPos(window, &xpos, &ypos);

    offset.x = (float)xpos - lastMousePos.x;
    offset.y = lastMousePos.y - (float)ypos;

    lastMousePos.x = (float)xpos;
    lastMousePos.y = (float)ypos;

    return offset;
}

void input::resetMouseOffset()
{
    double xpos;
    double ypos;

    glfwGetCursorPos(window, &xpos, &ypos);

    lastMousePos.x = (float)xpos;
    lastMousePos.y = (float)ypos;
}
