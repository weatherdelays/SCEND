#define STB_IMAGE_IMPLEMENTATION

#include "engine/camera.hpp"
#include "engine/model.hpp"
#include "engine/terrain.hpp"

// screen size
int W = 1080;
int H = 1080;

std::vector<float> vertices =
{
    // position              // color                     // tex coords
    0.5f,  0.5f,  0.5f,      1.0f, 0.0f, 0.0f, 1.0f,      1.0f, 1.0f,      // front top right
   -0.5f,  0.5f,  0.5f,      0.0f, 1.0f, 0.0f, 1.0f,      0.0f, 1.0f,      // front top left
   -0.5f, -0.5f,  0.5f,      0.0f, 0.0f, 1.0f, 1.0f,      0.0f, 0.0f,      // front bottom left
    0.5f, -0.5f,  0.5f,      0.0f, 0.0f, 1.0f, 1.0f,      1.0f, 0.0f,      // front bottom right
    0.5f,  0.5f, -0.5f,      1.0f, 0.0f, 0.0f, 1.0f,      0.0f, 1.0f,      // back top right
   -0.5f,  0.5f, -0.5f,      0.0f, 1.0f, 0.0f, 1.0f,      1.0f, 1.0f,      // back top left
   -0.5f, -0.5f, -0.5f,      0.0f, 0.0f, 1.0f, 1.0f,      1.0f, 0.0f,      // back bottom left
    0.5f, -0.5f, -0.5f,      0.0f, 0.0f, 1.0f, 1.0f,      0.0f, 0.0f,      // back bottom right
};

std::vector<unsigned int> indices
{
    0, 1, 2,
    0, 2, 3,

    0, 1, 4,
    1, 4, 5,

    1, 2, 5,
    2, 5, 6,

    2, 3, 6,
    3, 6, 7,

    3, 4, 7,
    0, 3, 4,

    4, 5, 6,
    4, 6, 7,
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

    glEnable(GL_DEPTH_TEST);

    shader defaultShader;
    defaultShader.init("../../src/shaders/default.vert", "../../src/shaders/default.frag");

    camera cam(window, defaultShader);
    cam.init(glm::vec3(0.0f, 0.0f, 0.0f), W, H);

    terrain ter;
    ter.generate(256, 256, 1.0f, 5.0f, 0.5f, 42);

    std::vector<model> models
    {
        /*
        model
        (
            "square",
            vertices,
            indices,
            "../../assets/panting.png",
            glm::vec3(0.0f, 0.0f, -1.0f),
            glm::vec3(0.0f),
            glm::vec3(1.0f)
        )
        */

        model
        (
            "terrain",
            ter.vertices,
            ter.indices,
            "../../assets/notexture.png",
            glm::vec3(-64.0f, -5.0f, -64.0f),
            glm::vec3(0.0f),
            glm::vec3(1.0f)
        )
    };

    while(!glfwWindowShouldClose(window))
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        cam.update();

        for(model& m : models)
        {
            m.draw(defaultShader);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}