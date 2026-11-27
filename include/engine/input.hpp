#pragma once

#include "engine/window.hpp"

#include "utils.hpp"

class input
{
public:

    void init(window& w);

    // returns true as long as the key/button is pressed
    bool isKeyPressed(int key);
    bool isMouseButtonPressed(int button);

    // returns true only on the first frame the key/button is pressed
    bool keyPress(int key);
    bool mouseButtonPress(int button);

    glm::vec2 getMouseOffset();
    void resetMouseOffset();

private:

    window wndw;

    glm::vec2 lastMousePos;

    // stores a bool for each valid key and mouse button
    // for the key and mouse button press functions
    bool keyInitPress[GLFW_KEY_LAST + 1] = {};
    bool mouseButtonInitPress[GLFW_MOUSE_BUTTON_LAST + 1] = {};

};