#pragma once

#include "glad/glad.h"
#include "GLFW/glfw3.h"

// glm includes
#include "glm/glm.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/noise.hpp"

// stdlib
#include <iostream>
#include <string>
#include <vector>

#include <fstream>
#include <sstream>

// return the contents of a file
inline std::string readFile(std::string& path)
{
    std::ifstream file(path);

    if (!file)
    {
        throw std::runtime_error("failed to open file: " + path);
    }

    std::stringstream s;
    s << file.rdbuf();
    return s.str();
}