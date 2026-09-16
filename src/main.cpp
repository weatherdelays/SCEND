#include "engine/buffers.hpp"
#include "engine/camera.hpp"
#include "engine/texture.hpp"

// screen size
int W = 1080;
int H = 1080;

std::vector<float> vertices =
{
    // position             // color                     // tex coords
    0.5f,  0.5f, 0.0f,      1.0f, 0.0f, 0.0f, 1.0f,      1.0f, 1.0f,      // top right
   -0.5f,  0.5f, 0.0f,      0.0f, 1.0f, 0.0f, 1.0f,      0.0f, 1.0f,      // top left
   -0.5f, -0.5f, 0.0f,      0.0f, 0.0f, 1.0f, 1.0f,      0.0f, 0.0f,      // bottom left
    0.5f, -0.5f, 0.0f,      0.0f, 0.0f, 1.0f, 1.0f,      1.0f, 0.0f,      // bottom right
};

std::vector<unsigned int> indices
{
    0, 1, 2,
    0, 2, 3,
};

int main()
{
    if(!glfwInit()) { return -1; }

    // OpenGL / window properites
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);

    GLFWwindow* window = glfwCreateWindow(W, H, "Hello, World!", nullptr, nullptr);
    if(window == nullptr) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);

    if(!gladLoadGL()) { glfwDestroyWindow(window); glfwTerminate(); return -1; }
    glViewport(0, 0, W, H);

    shader defaultShader;
    defaultShader.init("../../src/shaders/default.vert", "../../src/shaders/default.frag");

    VAO vao;
    VBO vbo;
    EBO ebo;

    vao.init();
    vbo.init(vertices, vertices.size() * sizeof(float));
    ebo.init(indices, indices.size() * sizeof(unsigned int));

    vao.setAttrib(0, 3, 9 * sizeof(float), (void*)0);
    vao.setAttrib(1, 4, 9 * sizeof(float), (void*)(3 * sizeof(float)));
    vao.setAttrib(2, 2, 9 * sizeof(float), (void*)(7 * sizeof(float)));

    texture defaultTexture;
    defaultTexture.init("../../assets/panting.png", 0);
    defaultShader.setInt("tex0", 0);

    camera cam(window, defaultShader);
    cam.init(glm::vec3(0.0f, 0.0f, 1.0f), W, H);

    while(!glfwWindowShouldClose(window))
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        cam.update();

        defaultShader.use();
        vao.bind();

        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}