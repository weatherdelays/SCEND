#define STB_IMAGE_IMPLEMENTATION

#include "engine/camera.hpp"
#include "engine/GUI.hpp"

// screen size
int x = 1440;
int y = 1080;

std::vector<model> models {};

objectTypes objects { models };

int main()
{
    if(!glfwInit()) { return -1; }

    window wndw;
    wndw.init(x, y, "terrain!");

    shader defaultShader;
    defaultShader.init("assets/shaders/default.vert", "assets/shaders/default.frag");

    camera cam;
    cam.init(glm::vec3(0.0f), x, y);

    input inpt;
    inpt.init(wndw);

    GUI gui;
    gui.init(wndw);

    models.push_back
    (
        model
        (
            "cube",
            "assets/models/cube.obj",
            "assets/textures/panting.png",
            glm::vec3(0.0f),
            glm::vec3(0.0f),
            glm::vec3(1.0f)
        )
    );

    while(!wndw.shouldClose())
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        cam.update(wndw, defaultShader, inpt);

        for(model& m : objects.models)
        {
            m.draw(defaultShader);
        }

        gui.newFrame();
        gui.drawObjectsMenu(objects, inpt);
        gui.drawPropertiesMenu(objects);
        gui.render();

        wndw.swapBuffers();
        glfwPollEvents();
    }

    wndw.destroy();
    glfwTerminate();

    return 0;
}