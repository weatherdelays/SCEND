#pragma once

#include "stb_image.h"

#include "../utils.hpp"

class texture
{
    public:

    void init(std::string path, int index);

    unsigned int ID;

    int width, height, channelCount;

    void bind();
    void unbind();
};