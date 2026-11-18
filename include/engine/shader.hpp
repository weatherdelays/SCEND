#pragma once

#include "utils.hpp"

class shader
{
public:

    void init(std::string vertPath, std::string fragPath);

    void link();
    void use();

    // shader uniform functions
    void setInt(const char* uniform, int value);
    void setFloat(const char* uniform, float value);
    void setMat4(const char* uniform, glm::mat4 value);

private:

    unsigned int program, vertShader, fragShader;
};