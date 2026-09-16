#pragma once

#include "../utils.hpp"

class shader
{
public:

    void init(std::string vertPath, std::string fragPath);

    unsigned int program, vertShader, fragShader;

    void link();
    void use();

    void setInt(const char* uniform, int value);
    void setMat4(const char* uniform, glm::mat4 value);
};