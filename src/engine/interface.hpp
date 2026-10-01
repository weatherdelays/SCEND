#pragma once

#include "terrain.hpp"

#include "../utils.hpp"

#include "imgui.h"
#include "backends/imgui_impl_glfw.h"
#include "backends/imgui_impl_opengl3.h"

class interface
{
public:

    void init(GLFWwindow* window);
    void drawTerrainWindow(terrain& ter);

private:

    int terrainResX = 256;
    int terrainResY = 256;
    float terrainVertexDistance = 1.0f;
    float terrainHeighScale = 5.0f;
    float terrainNoiseScale = 0.5f;
    
};