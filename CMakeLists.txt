cmake_minimum_required(VERSION 3.10.0)
project(scend)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)

include(cmake/deps.cmake)

file(GLOB SRC "src/engine/*.cpp")

add_executable(scend
    src/main.cpp
    ${SRC}

    external/glad/src/glad.c
    ${IMGUI}
)

target_include_directories(scend PRIVATE
    include/
    external/glad/include/
    external/imgui/
    external/stb/
)

target_link_libraries(scend PRIVATE
    OpenGL::GL
    glfw
    glm::glm
    assimp::assimp
)