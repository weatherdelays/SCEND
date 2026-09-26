#pragma once

#include "stb_image.h"

#include "../utils.hpp"

class texture
{
public:

    texture(const char* path, int index);

    unsigned int ID;

    int width, height, channelCount;

    void bind();
    void unbind();
};