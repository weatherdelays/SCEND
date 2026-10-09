#pragma once

#include "engine/terrain.hpp"
#include "engine/window.hpp"

#include "utils.hpp"

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

class GUI
{
public:

    void init(window& wndw);
    void drawTerrainWindow(terrain& ter);

private:

    terrainParams params =
    {
        256,    // resX
        256,    // resY
        1.0f,   // vertDistance
        5.0f,   // heightScale
        0.5f    // noiseScale
    };
    
};