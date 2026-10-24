#include "engine/window.hpp"

void window::init(int width, int height, const char* title)
{
    this->width = width;
    this->height = height;

    // OpenGL / window properites
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    wndw = glfwCreateWindow(width, height, title, nullptr, nullptr);
    if(wndw == nullptr) { glfwTerminate(); return; }

    glfwMakeContextCurrent(wndw);

    if(!gladLoadGL()) { glfwDestroyWindow(wndw); glfwTerminate(); return; }
    glViewport(0, 0, width, height);

    glEnable(GL_DEPTH_TEST);
}

void window::swapBuffers() { glfwSwapBuffers(wndw); }

GLFWwindow* window::getWindow() { return wndw; }

bool window::shouldClose() { return glfwWindowShouldClose(wndw); }

void window::destroy() { glfwDestroyWindow(wndw); }
