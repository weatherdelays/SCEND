// required for texture loading
#define STB_IMAGE_IMPLEMENTATION

#include "engine/camera.hpp"
#include "engine/interface.hpp"

// screen size
int x = 1440;
int y = 1080;

// object storage
std::vector<model> models {};
std::vector<terrain> terrains {};
objects objs { models, terrains };

int main()
{
    if(!glfwInit()) { return -1; }

    // create objects
    window wndw;
    shader defaultShader;
    camera cam;
    input inpt;
    interface ui;

    // init objects
    wndw.init(x, y, "SCEND (v0.1)");
    defaultShader.init("assets/shaders/default.vert", "assets/shaders/default.frag");
    cam.init(glm::vec3(0.0f), x, y);
    inpt.init(wndw);
    ui.init(wndw);

    // create test object
    models.push_back
    (
        model
        (
            "test cube",
            "assets/models/engine/cube.obj",
            "assets/textures/panting.png",
            glm::vec3(0.0f), glm::vec3(0.0f), glm::vec3(1.0f)
        )
    );

    // program loop
    while(!wndw.shouldClose())
    {
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // set time uniform in shader, mainly for cos function
        defaultShader.setFloat("time", static_cast<float>(glfwGetTime()));

        cam.update(wndw, defaultShader, inpt);

        // UI rendering loop
        ui.newFrame();
        ui.drawObjectsMenu(objs, defaultShader, inpt); // <- this is just the starting point
        ui.render();                                   //    for every other window to be drawn

        wndw.swapBuffers();
        glfwPollEvents();
    }

    // end program
    wndw.destroy();
    glfwTerminate();

    return 0;
}