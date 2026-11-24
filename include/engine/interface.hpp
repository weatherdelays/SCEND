#pragma once

#include "engine/terrain.hpp"
#include "engine/window.hpp"
#include "engine/input.hpp"

#include "utils.hpp"

#include "imgui.h"
#include "imgui_internal.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"
#include "misc/cpp/imgui_stdlib.h"

#include <filesystem>

struct objects
{
    std::vector<model>& models;
    std::vector<terrain>& terrains;
};

class interface
{
public:

    void init(window& wndw);

    void newFrame();
    void render();

    void drawObjectsMenu(objects& objs, shader& s, input& inpt);
    void drawAddMenu(objects& objs);
    void drawTerrainMenu(objects& objs);
    void drawPropertiesMenu(objects& objs);

private:

    const ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;

    float screenSizeX = 0;
    float screenSizeY = 0;

    int selectedObject = -1;
    float selectTime = 0.0f;

    terrainParams defaultParams =
    {
        256,    // resX
        256,    // resY
        0.1f,   // vertDistance
        5.0f,   // heightScale
        0.5f    // noiseScale
    };

    terrainParams inputParams;

    terrainParams initParams; // used for 

    void drawObjectTypeProperties(objects& objs, objectTypes type);

    bool openAddMenu = false;
    bool openTerrainMenu = false;

    // gives a single frame buffer when deselcting an object
    // allowing ImGui to update the values instead of ignoring them
    bool deselectBuffer = false;
};