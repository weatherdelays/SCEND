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

// holds every type of object
struct objects
{
    std::vector<model>& models;
    std::vector<terrain>& terrains;
};

class interface
{
public:

    void init(window& wndw);

    // run before drawing windows
    void newFrame();

    // run after drawing windows
    void render();

    // UI windows
    void drawObjectsMenu(objects& objs, shader& s, input& inpt);
    void drawAddMenu(objects& objs);
    void drawTerrainMenu(objects& objs);
    void drawPropertiesMenu(objects& objs);

private:

    // universal window flags
    const ImGuiWindowFlags windowFlags = ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;

    float screenSizeX = 0;
    float screenSizeY = 0;

    int selectedObject = -1;

    // used just to make the selection effect start
    // from the beginning when selecting a new object
    float selectTime = 0.0f;

    // terrain parameters
    terrainParams inputParams;      // stores the input values from the terrain creation window
    terrainParams initParams;       // used to store the input params when selecting a terrain object
    terrainParams defaultParams =
    {
        256,    // resX
        256,    // resY
        0.1f,   // vertDistance
        5.0f,   // heightScale
        0.5f    // noiseScale
    };

    // draws specific properties based on the type that an object is
    // ex. terrain regeneration properties are for terrain objects only
    void drawObjectTypeProperties(objects& objs, objectTypes type);

    // conditional window bools
    bool openAddMenu = false;
    bool openTerrainMenu = false;

    // gives a single frame buffer when deselcting an object
    // allowing ImGui to update the values instead of ignoring them
    bool deselectBuffer = false;
};