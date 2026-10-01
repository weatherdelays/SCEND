#include "interface.hpp"

void interface::init(GLFWwindow* window)
{
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 460");
}

void interface::drawTerrainWindow(terrain& ter)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("TERRAIN");

    // register UI elements

    ImGui::InputInt("RESOLUTION (X)", &terrainResX);
    ImGui::InputInt("RESOLUTION (Y)", &terrainResY);

    ImGui::InputFloat("VERTEX DISTANCE", &terrainVertexDistance);
    ImGui::InputFloat("HEIGHT SCALE", &terrainHeighScale);
    ImGui::InputFloat("NOISE SCALE", &terrainNoiseScale);

    if(ImGui::Button("REGENERATE"))
    {
        ter.generate
        (
            terrainResX, terrainResY, terrainVertexDistance, terrainHeighScale, terrainNoiseScale
        );
    }

    ImGui::End();

    // draw UI elements
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}