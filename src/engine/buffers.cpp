#include "engine/buffers.hpp"

void EBO::init(std::vector<unsigned int>& indices, size_t size)
{
    glGenBuffers(1, &ID);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);

    glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices.data(), GL_STATIC_DRAW);
}

void EBO::bind() { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID); }

void EBO::unbind() { glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0); }

void EBO::cleanup()
{
    if(ID != 0)
    {
        glDeleteBuffers(1, &ID);
        ID = 0;
    }
}

//////////////////////////////////////////

void VBO::init(std::vector<vertex>& vertices, size_t size)
{
    glGenBuffers(1, &ID);
    glBindBuffer(GL_ARRAY_BUFFER, ID);

    glBufferData(GL_ARRAY_BUFFER, size, vertices.data(), GL_STATIC_DRAW);
}

void VBO::bind() { glBindBuffer(GL_ARRAY_BUFFER, ID); }

void VBO::unbind() { glBindBuffer(GL_ARRAY_BUFFER, 0); }

void VBO::cleanup()
{   
    if(ID != 0)
    {
        glDeleteBuffers(1, &ID);
        ID = 0;
    }
}

//////////////////////////////////////////

void VAO::init()
{
    glGenVertexArrays(1, &ID);
    glBindVertexArray(ID);
}

void VAO::bind() { glBindVertexArray(ID); }

void VAO::unbind() { glBindVertexArray(0); }

void VAO::setAttrib(int index, int size, GLsizei stride, const void* offset)
{
    /*
    
        index is the layout position in the shader                                                          ex. layout (location = x) in vec3 aPos;
        size is the amount of data points for that specific attribute                                       ex. color would be 4 for RGBA
        stride is the total amount of data points for the vertex multiplied by the size of the data type    ex. x * sizeof(float)
        offset is the distance between the current attribute and the start of the array                     ex. (void*)(x * sizeof(float))

    */

    glVertexAttribPointer(index, size, GL_FLOAT, GL_FALSE, stride, offset);
    glEnableVertexAttribArray(index);
}

void VAO::cleanup()
{
    if(ID != 0)
    {
        glDeleteVertexArrays(1, &ID);
        ID = 0;
    }
}
