#include "engine/shader.hpp"
#include "engine/buffers.hpp"

// screen size
int W = 1080;
int H = 1080;

std::vector<float> vertices =
{
    // position             // color
    0.0f,  0.5f, 0.0f,      1.0f, 0.0f, 0.0f, 1.0f,      // top
   -0.5f, -0.5f, 0.0f,      0.0f, 1.0f, 0.0f, 1.0f,      // left
    0.5f, -0.5f, 0.0f,      0.0f, 0.0f, 1.0f, 1.0f,      // right
};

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

    glfwMakeContextCurrent(window);

    if(!gladLoadGL()) { glfwDestroyWindow(window); glfwTerminate(); return -1; }
    glViewport(0, 0, W, H);

    shader defaultShader;
    defaultShader.init("../../src/shaders/default.vert", "../../src/shaders/default.frag");

    VAO vao;
    VBO vbo;

    vao.init();
    vbo.init(vertices, vertices.size() * sizeof(float));

    vao.setAttrib(0, 3, 7 * sizeof(float), (void*)0);
    vao.setAttrib(1, 4, 7 * sizeof(float), (void*)(3 * sizeof(float)));

    while(!glfwWindowShouldClose(window))
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        defaultShader.use();
        vao.bind();

        glDrawArrays(GL_TRIANGLES, 0, 3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}