cmake_minimum_required(VERSION 3.10.0)
project(engine)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)

add_subdirectory(external/assimp)
add_subdirectory(external/glfw)
add_subdirectory(external/glm)

file(GLOB IMGUI
    "external/imgui/*.cpp"
    "external/imgui/misc/cpp/*.cpp"
    "external/imgui/backends/imgui_impl_glfw.cpp"
    "external/imgui/backends/imgui_impl_opengl3.cpp"
)

file(GLOB SRC "src/engine/*.cpp")

add_executable(engine
    src/main.cpp
    ${SRC}

    external/glad/src/glad.c
    ${IMGUI}
)

target_include_directories(engine PRIVATE
    include/
    
    external/glad/include/
    external/stb/
    external/imgui/
)

target_link_libraries(engine PRIVATE OpenGL::GL assimp::assimp glfw glm::glm)