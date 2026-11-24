#include "engine/texture.hpp"

texture::texture(std::string path, int index)
{
    std::string rootPath = "../../" + path;

    glGenTextures(1, &ID);
    glActiveTexture(GL_TEXTURE0 + index);
    glBindTexture(GL_TEXTURE_2D, ID);

    // texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    stbi_set_flip_vertically_on_load(true);

    // various fixes for texture loading issues
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    // load texture
    unsigned char* data = stbi_load(rootPath.c_str(), &width, &height, &channelCount, 0);
    std::cout << "loading texture at path: " << rootPath << "\n" << "WIDTH: " << width << " HEIGHT: " << height << " CHANNELS: " << channelCount << std::endl;

    // find image format
    GLuint imageFormat;
    switch(channelCount)
    {
        case 1:
            imageFormat = GL_RED;
            break;
        case 2:
            imageFormat = GL_RG;
            break;
        case 3:
            imageFormat = GL_RGB;
            break;
        case 4:
            imageFormat = GL_RGBA;
            break;
        default:
            std::cout << "unsupported image format" << std::endl;
            stbi_image_free(data);
            return;
    }

    if(data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, imageFormat, width, height, 0, imageFormat, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "failed to load texture at path: " << rootPath << std::endl;
    }
    stbi_image_free(data);
}

void texture::bind() { glBindTexture(GL_TEXTURE_2D, ID); }
void texture::unbind() { glBindTexture(GL_TEXTURE_2D, 0); }
