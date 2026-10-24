#include "engine/GUI.hpp"

void GUI::init(window& wndw)
{
    screenSizeX = (float)wndw.width;
    screenSizeY = (float)wndw.height;

    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 1.5f;
    ImGui::GetStyle().ScaleAllSizes(1.5f);

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(wndw.getWindow(), true);
    ImGui_ImplOpenGL3_Init("#version 460");
}

void GUI::newFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void GUI::render()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void GUI::drawObjectsMenu(objectTypes& objects, input& inpt)
{
    ImGui::SetNextWindowPos(ImVec2(screenSizeX - (screenSizeX / 3), 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(screenSizeX / 3, screenSizeY / 4), ImGuiCond_Always);

    ImGui::Begin("OBJECTS", false, windowFlags);

    // register GUI elements

    if(ImGui::BeginListBox("##OBJECTS", ImVec2(-1.0f, 160.0f)))
    {
        for(unsigned int i = 0; i < objects.models.size(); i++)
        {
            bool isSelected = (i == selectedObject);

            std::string objID = objects.models[i].name + "##" + std::to_string(i);
            if(ImGui::Selectable(objID.c_str(), isSelected))
            {
                selectedObject = i;
            }
        }

        ImGui::EndListBox();

        // delete objects
        if(inpt.keyPress(GLFW_KEY_DELETE) && selectedObject != -1)
        {
            objects.models.erase(objects.models.begin() + selectedObject);
            selectedObject = -1;
        }
    }

    if(ImGui::Button("ADD +", ImVec2(-1.0f, 50.0f))) { openAddMenu = true; }
    if(openAddMenu) { drawAddMenu(objects); }

    ImGui::End();
}

void GUI::drawAddMenu(objectTypes &objects)
{
    // set window position and size
    ImVec2 windowPos  = ImVec2(screenSizeX - (screenSizeX / 3) - (screenSizeX / 10), 0.0f);
    ImVec2 windowSize = ImVec2(screenSizeX / 10, (screenSizeY / 4) + (screenSizeY / 6) + 5);
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    ImGui::Begin("ADD +", false, windowFlags);

    // register GUI elements

    ImGui::Text("MODELS:");

    if(ImGui::Selectable("- CUBE"))
    {
        objects.models.push_back
        (
            model
            (
                "new object",
                "assets/models/cube.obj",
                "assets/textures/notexture.png",
                glm::vec3(0.0f),
                glm::vec3(0.0f),
                glm::vec3(1.0f)
            )
        );

        openAddMenu = false;
    }

    ImGui::Text("TERRAIN: ");

    if(ImGui::Selectable("- TERRAIN"))
    {

    }

    ImGui::End();
}

void GUI::drawPropertiesMenu(objectTypes& objects)
{
    // set window position and size
    ImVec2 windowPos  = ImVec2(screenSizeX - (screenSizeX / 3), screenSizeY / 4);
    ImVec2 windowSize = ImVec2(screenSizeX / 3, (screenSizeY / 6) + 5);
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    ImGui::Begin("PROPERTIES", false, windowFlags);

    // register GUI elements

    if(selectedObject != -1)
    {
        // name
        std::string nameInput = objects.models[selectedObject].name;

        ImGui::InputText("NAME", &nameInput);
        if(ImGui::IsItemDeactivated() && nameInput != "")
        {
            objects.models[selectedObject].name = nameInput;
        }

        // position
        glm::vec3 posInput = objects.models[selectedObject].position;

        ImGui::InputFloat3("POSITION", &posInput.x);
        if(ImGui::IsItemDeactivated())
        {
            objects.models[selectedObject].position = posInput;
        }

        // rotation
        glm::vec3 rotInput = objects.models[selectedObject].rotation;

        ImGui::InputFloat3("ROTATION", &rotInput.x);
        if(ImGui::IsItemDeactivated())
        {
            objects.models[selectedObject].rotation = rotInput;
        }

        // scale
        glm::vec3 scaleInput = objects.models[selectedObject].scale;

        ImGui::InputFloat3("SCALE", &scaleInput.x);
        if(ImGui::IsItemDeactivated())
        {
            objects.models[selectedObject].scale = scaleInput;
        }
    }

    ImGui::End();
}

void GUI::drawTerrainWindow(terrain &ter)
{
    // set window position and size
    //ImVec2 windowPos  = ImVec2( put stuff in here :P );
    //ImVec2 windowSize = ImVec2( also in here too );
    //ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    //ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    ImGui::Begin("TERRAIN", false, windowFlags);

    // register GUI elements

    ImGui::InputInt("RESOLUTION (X)", &params.resX);
    ImGui::InputInt("RESOLUTION (Y)", &params.resY);

    ImGui::InputFloat("VERTEX DISTANCE", &params.vertDistance);
    ImGui::InputFloat("HEIGHT SCALE", &params.heightScale);
    ImGui::InputFloat("NOISE SCALE", &params.noiseScale);

    if(ImGui::Button("REGENERATE"))
    {
        
    }

    ImGui::End();
}
