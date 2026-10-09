#pragma once

#include "utils.hpp"

class window
{
public:

    void init(int width, int height, const char* title);

    void swapBuffers();

    GLFWwindow* getWindow();

    bool shouldClose();
    void destroy();

private:

    GLFWwindow* wndw = nullptr;

};