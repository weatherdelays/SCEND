#pragma once

#include "stb_image.h"

#include "utils.hpp"

class texture
{
public:

    texture(std::string path, int index);

    void bind();
    void unbind();

private:
    
    unsigned int ID;

    int width, height, channelCount;
};