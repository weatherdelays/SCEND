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

    int width = 0;
    int height = 0;

private:

    GLFWwindow* wndw = nullptr;

};