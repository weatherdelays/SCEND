cmake_minimum_required(VERSION 3.10.0)
project(engine)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)

add_subdirectory(external/glfw)
add_subdirectory(external/glm)

add_executable(engine
    src/main.cpp

    src/engine/buffers.cpp
    src/engine/camera.cpp
    src/engine/input.cpp
    src/engine/mesh.cpp
    src/engine/model.cpp
    src/engine/shader.cpp
    src/engine/terrain.cpp
    src/engine/texture.cpp

    external/glad/src/glad.c
)

target_include_directories(engine PRIVATE
    external/glad/include
    external/stb
)

target_link_libraries(engine PRIVATE OpenGL::GL glfw glm::glm)