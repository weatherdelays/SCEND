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

void GUI::drawObjectsMenu(objectTypes& objects, shader& s, input& inpt)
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
                selectTime = static_cast<float>(glfwGetTime());
                selectedObject = i;
            }
        }

        ImGui::EndListBox();

        // deselect selected object when clicking outside of any GUI element
        if(inpt.mouseButtonPress(GLFW_MOUSE_BUTTON_1) && !ImGui::IsAnyItemHovered() && selectedObject != -1)
        {
            deselectBuffer = true;
        }

        // delete the selected object when pressing the delete key
        if(inpt.keyPress(GLFW_KEY_DELETE) && selectedObject != -1)
        {
            objects.models.erase(objects.models.begin() + selectedObject);
            selectedObject = -1;
        }
    }

    if(ImGui::Button(openAddMenu || openTerrainMenu ? "CLOSE -" : "ADD +", ImVec2(-1.0f, 50.0f)))
    {
        if(openAddMenu || openTerrainMenu) { openAddMenu = false; openTerrainMenu = false; }
        else { openAddMenu = true; }
    }

    if(selectedObject != -1) { drawPropertiesMenu(objects); }

    if(openAddMenu) { drawAddMenu(objects); }
    else if(openTerrainMenu) { drawTerrainMenu(objects); }

    s.setFloat("selectTime", selectTime);

    // draw objects
    for(unsigned int i = 0; i < objects.models.size(); i++)
    {
        if(i == selectedObject) { s.setInt("isSelected", true); }
        else { s.setInt("isSelected", false); }
        
        objects.models[i].draw(s);
    }

    ImGui::End();
}

void GUI::drawAddMenu(objectTypes& objects)
{
    // set window position and size
    ImVec2 windowPos  = ImVec2(screenSizeX - (screenSizeX / 3) - (screenSizeX / 8), 0.0f);
    ImVec2 windowSize = ImVec2(screenSizeX / 8, 0.0f);
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    ImGui::Begin("ADD +", false, windowFlags);

    // register GUI elements

    ImGui::Text("BASIC:");

    if(ImGui::Selectable("- CUBE"))
    {
        objects.models.push_back
        (
            model
            (
                "new cube", MODEL,
                "assets/models/engine/cube.obj",
                "assets/textures/engine/none.png",
                glm::vec3(0.0f), glm::vec3(0.0f), glm::vec3(1.0f)
            )
        );

        openAddMenu = false;
        openTerrainMenu = false;
    }

    ImGui::Text("MISC:");

    if(ImGui::Selectable("- TERRAIN"))
    {
        openAddMenu = false;
        openTerrainMenu = true;
    }

    ImGui::End();
}

void GUI::drawTerrainMenu(objectTypes &objects)
{
    // set window position and size
    ImVec2 windowPos  = ImVec2(screenSizeX - (screenSizeX / 3) - (screenSizeX / 8), 0.0f);
    ImVec2 windowSize = ImVec2(screenSizeX / 8, 0.0f);
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    ImGui::Begin("NEW TERRAIN", false, windowFlags);

    static terrainParams inputParams = defaultParams;

    // register GUI elements

    ImGui::PushItemWidth(-1.0f);

    ImGui::Text("RES (X)");
    ImGui::InputInt("##RESX", &inputParams.resX, 0, 0);
    ImGui::Text("RES (Y)");
    ImGui::InputInt("##RESY", &inputParams.resY, 0, 0);
    ImGui::Text("VERT DISTANCE");
    ImGui::InputFloat("##VERTDISTANCE", &inputParams.vertDistance);
    ImGui::Text("HEIGHT SCALE");
    ImGui::InputFloat("##HEIGHTSCALE", &inputParams.heightScale);
    ImGui::Text("NOISE SCALE");
    ImGui::InputFloat("##NOISESCALE", &inputParams.noiseScale);

    if(ImGui::Button("GENERATE", ImVec2(-1.0f, 50.0f)))
    {
        openTerrainMenu = false;
        generateTerrain(objects, inputParams);
    }

    ImGui::PopItemWidth();

    ImGui::End();
}

void GUI::drawPropertiesMenu(objectTypes& objects)
{
    // set window position and size
    ImVec2 windowPos  = ImVec2(screenSizeX - (screenSizeX / 3), screenSizeY / 4);
    ImVec2 windowSize = ImVec2(screenSizeX / 3, 0.0f);
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    ImGui::Begin("PROPERTIES", false, windowFlags);

    // register GUI elements

    if(selectedObject != -1 || deselectBuffer)
    {
        model& selected = objects.models[selectedObject];

        // name
        std::string nameInput = selected.name;

        ImGui::InputText("NAME", &nameInput);
        if(ImGui::IsItemDeactivated() && nameInput != "")
        {
            selected.name = nameInput;
        }

        // position
        glm::vec3 posInput = selected.position;

        ImGui::InputFloat3("POSITION", &posInput.x);
        if(ImGui::IsItemDeactivated())
        {
            selected.position = posInput;
        }

        // rotation
        glm::vec3 rotInput = selected.rotation;

        ImGui::InputFloat3("ROTATION", &rotInput.x);
        if(ImGui::IsItemDeactivated())
        {
            selected.rotation = rotInput;
        }

        // scale
        glm::vec3 scaleInput = selected.scale;

        ImGui::InputFloat3("SCALE", &scaleInput.x);
        if(ImGui::IsItemDeactivated())
        {
            selected.scale = scaleInput;
        }

        // draw type specific properties
        drawObjectTypeProperties(selected);

        if(deselectBuffer)
        {
            deselectBuffer = false;
            selectedObject = -1;
        }
    }

    ImGui::End();
}

void GUI::generateTerrain(objectTypes& objects, terrainParams params)
{
    terrain ter;
    ter.generate(params);

    objects.models.push_back
    (
        model
        (
            "new terrain", TERRAIN,
            ter.getVertices(), ter.getIndices(),
            "assets/textures/engine/none.png",
            glm::vec3(0.0f), glm::vec3(0.0f), glm::vec3(1.0f)
        )
    );

    ter.cleanup();
}

void GUI::drawObjectTypeProperties(model& m)
{
    objectType type = m.type;

    if(type == MODEL)
    {

    }

    if(type == TERRAIN)
    {
        static terrainParams inputParams = defaultParams;

        ImGui::NewLine();

        ImGui::Text("TERRAIN PROPERTIES:");

        ImGui::InputInt("RES (X)", &inputParams.resX, 0, 0);
        ImGui::InputInt("RES (Y)", &inputParams.resY, 0, 0);
        ImGui::InputFloat("VERT DISTANCE", &inputParams.vertDistance);
        ImGui::InputFloat("HEIGHT SCALE", &inputParams.heightScale);
        ImGui::InputFloat("NOISE SCALE", &inputParams.noiseScale);

        if(ImGui::Button("REGENERATE", ImVec2(-1.0f, 50.0f)))
        {
            terrain ter;
            ter.generate(inputParams);

            m.regenerateModel(ter.getVertices(), ter.getIndices(), "assets/textures/engine/none.png");

            ter.cleanup();
        }
    }
}