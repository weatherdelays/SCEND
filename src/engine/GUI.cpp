#include "engine/GUI.hpp"

void GUI::init(window& wndw)
{
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    (void)io;

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(wndw.getWindow(), true);
    ImGui_ImplOpenGL3_Init("#version 460");
}

void GUI::drawTerrainWindow(terrain& ter)
{
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    ImGui::Begin("TERRAIN");

    // register UI elements

    ImGui::InputInt("RESOLUTION (X)", &params.resX);
    ImGui::InputInt("RESOLUTION (Y)", &params.resY);

    ImGui::InputFloat("VERTEX DISTANCE", &params.vertDistance);
    ImGui::InputFloat("HEIGHT SCALE", &params.heightScale);
    ImGui::InputFloat("NOISE SCALE", &params.noiseScale);

    if(ImGui::Button("REGENERATE"))
    {
        ter.generate(params);
    }

    ImGui::End();

    // draw UI elements
    
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}