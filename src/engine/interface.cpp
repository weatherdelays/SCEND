#include "engine/interface.hpp"

void interface::init(window& wndw)
{
    screenSizeX = (float)wndw.width;
    screenSizeY = (float)wndw.height;

    // ImGui boilerplate
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = 1.5f;
    ImGui::GetStyle().ScaleAllSizes(1.5f);
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(wndw.getWindow(), true);
    ImGui_ImplOpenGL3_Init("#version 460");
}

void interface::newFrame()
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void interface::render()
{
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

void interface::drawObjectsMenu(objects& objs, shader& s, input& inpt)
{
    // later: use std::vector<std::variant<_>> to store a reference to every object
    // to allow for objects to be placed anywhere in the objects list instead of
    // an object by object basis (if that makes sense)

    ImGui::SetNextWindowPos(ImVec2(screenSizeX - (screenSizeX / 3), 0.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(screenSizeX / 3, screenSizeY / 4), ImGuiCond_Always);

    ImGui::Begin("OBJECTS", false, windowFlags);

    // register UI elements

    if(ImGui::BeginListBox("##OBJECTS", ImVec2(-1.0f, 160.0f)))
    {
        int offset = 0;

        for(unsigned int i = 0; i < objs.models.size(); i++)
        {
            bool isSelected = (i == selectedObject);

            std::string objID = "> " + objs.models[i].props.name + "##" + std::to_string(i);
            if(ImGui::Selectable(objID.c_str(), isSelected))
            {
                selectTime = static_cast<float>(glfwGetTime());
                selectedObject = i;
            }
        }

        offset += objs.models.size();

        for(unsigned int i = 0; i< objs.terrains.size(); i++)
        {
            bool isSelected = ((i + offset) == selectedObject);

            std::string objID = "> " + objs.terrains[i].props.name + "##" + std::to_string(i + offset);
            if(ImGui::Selectable(objID.c_str(), isSelected))
            {
                selectTime = static_cast<float>(glfwGetTime());
                selectedObject = i + offset;
                initParams = objs.terrains[i].currentParams;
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
            if(selectedObject < static_cast<int>(objs.models.size()))
            {
                objs.models.erase(objs.models.begin() + selectedObject);
            }
            else
            {
                objs.terrains.erase(objs.terrains.begin() + (selectedObject - objs.models.size()));
            }
            selectedObject = -1;
        }
    }

    if(ImGui::Button(openAddMenu || openTerrainMenu ? "CLOSE -" : "ADD +", ImVec2(-1.0f, 50.0f)))
    {
        if(openAddMenu || openTerrainMenu) { openAddMenu = false; openTerrainMenu = false; }
        else { openAddMenu = true; }
    }

    if(selectedObject != -1) { drawPropertiesMenu(objs); }

    if(openAddMenu) { drawAddMenu(objs); }
    else if(openTerrainMenu) { drawTerrainMenu(objs); }

    s.setFloat("selectTime", selectTime);

    // draw objects
    int offset = 0;

    for(unsigned int i = 0; i < objs.models.size(); i++)
    {
        if(i == selectedObject) { s.setInt("isSelected", true); }
        else { s.setInt("isSelected", false); }
        
        objs.models[i].draw(s);
    }

    offset += objs.models.size();

    for(unsigned int i = 0; i < objs.terrains.size(); i++)
    {
        if((i + offset) == selectedObject) { s.setInt("isSelected", true); }
        else { s.setInt("isSelected", false); }

        objs.terrains[i].draw(s);
    }

    ImGui::End();
}

void interface::drawAddMenu(objects& objs)
{
    // set window position and size
    ImVec2 windowPos  = ImVec2(screenSizeX - (screenSizeX / 3) - (screenSizeX / 8), 0.0f);
    ImVec2 windowSize = ImVec2(screenSizeX / 8, 0.0f);
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    ImGui::Begin("ADD +", false, windowFlags);

    // register UI elements

    ImGui::Text("BASIC:");

    if(ImGui::Selectable("> CUBE"))
    {
        objs.models.push_back
        (
            model
            (
                "new cube",
                "assets/models/engine/cube.obj",
                "assets/textures/engine/none.png",
                glm::vec3(0.0f), glm::vec3(0.0f), glm::vec3(1.0f)
            )
        );

        selectedObject = static_cast<int>(objs.models.size() - 1);

        openAddMenu = false;
        openTerrainMenu = false;
    }

    ImGui::Text("MISC:");

    if(ImGui::Selectable("> TERRAIN"))
    {
        openAddMenu = false;
        openTerrainMenu = true;
        inputParams = defaultParams;
    }

    ImGui::End();
}

void interface::drawTerrainMenu(objects& objs)
{
    // set window position and size
    ImVec2 windowPos  = ImVec2(screenSizeX - (screenSizeX / 3) - (screenSizeX / 8), 0.0f);
    ImVec2 windowSize = ImVec2(screenSizeX / 8, 0.0f);
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    ImGui::Begin("ADD +", false, windowFlags);

    // register UI elements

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
        objs.terrains.push_back
        (
            terrain
            (
                "new terrain",
                inputParams,
                "assets/textures/engine/none.png",
                glm::vec3(0.0f), glm::vec3(0.0f), glm::vec3(1.0f)
            )
        );

        selectedObject = static_cast<int>(objs.terrains.size() - 1 + objs.models.size());

        initParams = inputParams;

        openTerrainMenu = false;
    }

    ImGui::PopItemWidth();

    ImGui::End();
}

void interface::drawPropertiesMenu(objects& objs)
{
    // set window position and size
    ImVec2 windowPos  = ImVec2(screenSizeX - (screenSizeX / 3), screenSizeY / 4);
    ImVec2 windowSize = ImVec2(screenSizeX / 3, 0.0f);
    ImGui::SetNextWindowPos(windowPos, ImGuiCond_Always);
    ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

    ImGui::Begin("PROPERTIES", false, windowFlags);

    // register UI elements

    if(selectedObject != -1 || deselectBuffer)
    {   
        universalProperties* selectedProps;

        if(selectedObject < static_cast<int>(objs.models.size()))
        {
            selectedProps = &objs.models[selectedObject].props;
        }
        else
        {
            selectedProps = &objs.terrains[selectedObject - objs.models.size()].props;
        }
        
        // name
        std::string nameInput = selectedProps->name;

        ImGui::InputText("NAME", &nameInput);
        if(ImGui::IsItemDeactivated() && nameInput != "")
        {
            selectedProps->name = nameInput;
        }

        // position
        glm::vec3 posInput = selectedProps->position;

        ImGui::InputFloat3("POSITION", &posInput.x);
        if(ImGui::IsItemDeactivated())
        {
            selectedProps->position = posInput;
        }

        // rotation
        glm::vec3 rotInput = selectedProps->rotation;

        ImGui::InputFloat3("ROTATION", &rotInput.x);
        if(ImGui::IsItemDeactivated())
        {
            selectedProps->rotation = rotInput;
        }

        // scale
        glm::vec3 scaleInput = selectedProps->scale;

        ImGui::InputFloat3("SCALE", &scaleInput.x);
        if(ImGui::IsItemDeactivated())
        {
            selectedProps->scale = scaleInput;
        }

        // draw type specific properties
        drawObjectTypeProperties(objs, selectedProps->type);

        if(deselectBuffer)
        {
            deselectBuffer = false;
            selectedObject = -1;
        }
    }

    ImGui::End();
}

void interface::drawObjectTypeProperties(objects& objs, objectTypes type)
{
    // model properties
    if(type == MODEL)
    {
        // register selectable model box
        ImGui::NewLine();
        ImGui::Text("MODEL:");
        if(ImGui::BeginListBox("##MODEL", ImVec2(-1.0f, 160.0f)))
        {
            // goes through the models folder (and every subfolder) to find files
            for (const auto& entry : std::filesystem::recursive_directory_iterator("../../assets/models/"))
            {
                if (entry.is_regular_file())
                {
                    bool isSelected = entry.path().generic_string() == objs.models[selectedObject].selectedModel;

                    // register a selectable for each file found
                    std::string modelID = "> " + entry.path().filename().generic_string();
                    if(ImGui::Selectable(modelID.c_str(), isSelected) && !isSelected)
                    {
                        objs.models[selectedObject].selectedModel = entry.path().generic_string();
                        objs.models[selectedObject].loadNew(entry.path().generic_string().erase(0, 6), "N/A");
                    }
                }
            }

            ImGui::EndListBox();
        }

        // register selectable texture box
        ImGui::NewLine();
        ImGui::Text("TEXTURE:");
        if(ImGui::BeginListBox("##TEXTURE", ImVec2(-1.0f, 160.0f)))
        {
            // goes through the textures folder (and every subfolder) to find files
            for (const auto& entry : std::filesystem::recursive_directory_iterator("../../assets/textures/"))
            {
                if (entry.is_regular_file())
                {
                    bool isSelected = entry.path().generic_string() == objs.models[selectedObject].selectedTexture;

                    // register a selectable for each file found
                    std::string texID = "> " + entry.path().filename().generic_string();
                    if(ImGui::Selectable(texID.c_str(), isSelected) && !isSelected)
                    {
                        objs.models[selectedObject].selectedTexture = entry.path().generic_string();
                        objs.models[selectedObject].loadNew("N/A", entry.path().generic_string().erase(0, 6));
                    }
                }
            }

            ImGui::EndListBox();
        }
    }




    // terrain properties
    if(type == TERRAIN)
    {
        // register selectable texture box
        ImGui::NewLine();
        ImGui::Text("TEXTURE:");
        if(ImGui::BeginListBox("##TEXTURE", ImVec2(-1.0f, 160.0f)))
        {
            // goes through the textures folder (and every subfolder) to find files
            for (const auto& entry : std::filesystem::recursive_directory_iterator("../../assets/textures/"))
            {
                if (entry.is_regular_file())
                {
                    bool isSelected = entry.path().generic_string() == objs.terrains[selectedObject - objs.models.size()].selectedTexture;

                    // register a selectable for each file found
                    std::string texID = "> " + entry.path().filename().generic_string();
                    if(ImGui::Selectable(texID.c_str(), isSelected) && !isSelected)
                    {
                        objs.terrains[selectedObject - objs.models.size()].selectedTexture = entry.path().generic_string();
                        objs.terrains[selectedObject - objs.models.size()].updateTexture(entry.path().generic_string().erase(0, 6));
                    }
                }
            }

            ImGui::EndListBox();
        }

        terrain& ter = objs.terrains[selectedObject - objs.models.size()];

        // register terrain regen properties
        ImGui::NewLine();
        ImGui::Text("TERRAIN PROPERTIES:");
        ImGui::InputInt("RES (X)", &initParams.resX, 0, 0);
        ImGui::InputInt("RES (Y)", &initParams.resY, 0, 0);
        ImGui::InputFloat("VERT DISTANCE", &initParams.vertDistance);
        ImGui::InputFloat("HEIGHT SCALE", &initParams.heightScale);
        ImGui::InputFloat("NOISE SCALE", &initParams.noiseScale);

        if(ImGui::Button("REGENERATE", ImVec2(-1.0f, 50.0f)))
        {
            ter.currentParams = initParams;
            ter.generate(initParams);
        }
    }
}