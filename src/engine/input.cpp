#include "engine/input.hpp"

void input::init(window& w) { wndw = w; }

bool input::isKeyPressed(int key)               { return glfwGetKey(wndw.getWindow(), key); }
bool input::isMouseButtonPressed(int button)    { return glfwGetMouseButton(wndw.getWindow(), button); }

bool input::keyPress(int key)
{
    bool isPressed = isKeyPressed(key);

    if (isPressed && keyInitPress[key])
    {
        keyInitPress[key] = false;
        return true;
    }
    else if (!isPressed)
    {
        keyInitPress[key] = true;
    }

    return false;
}

bool input::mouseButtonPress(int button)
{
    bool isPressed = isMouseButtonPressed(button);

    if (isPressed && mouseButtonInitPress[button])
    {
        mouseButtonInitPress[button] = false;
        return true;
    }
    else if (!isPressed)
    {
        mouseButtonInitPress[button] = true;
    }

    return false;
}

glm::vec2 input::getMouseOffset()
{
    glm::vec2 offset;

    double xpos;
    double ypos;

    glfwGetCursorPos(wndw.getWindow(), &xpos, &ypos);

    offset.x = (float)xpos - lastMousePos.x;
    offset.y = lastMousePos.y - (float)ypos;

    lastMousePos.x = (float)xpos;
    lastMousePos.y = (float)ypos;

    return offset;
}

void input::resetMouseOffset()
{
    // mainly used to fix camera jumping issues
    
    double xpos;
    double ypos;

    glfwGetCursorPos(wndw.getWindow(), &xpos, &ypos);

    lastMousePos.x = (float)xpos;
    lastMousePos.y = (float)ypos;
}
