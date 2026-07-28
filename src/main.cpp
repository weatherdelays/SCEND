#include <iostream>

#include "GLFW/glfw3.h"

int W = 1080;
int H = 1080;

int main()
{
    if(!glfwInit()) { return -1; }

    // OpenGL / window properites
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    GLFWwindow* window = glfwCreateWindow(W, H, "tutorial_engine", nullptr, nullptr);
    if(window == nullptr) { glfwTerminate(); return -1; }

    while(!glfwWindowShouldClose(window))
    {
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}