#include "shader.hpp"

void shader::init(std::string vertPath, std::string fragPath)
{
    program = glCreateProgram();

    std::string vertCode = readFile(vertPath);
    std::string fragCode = readFile(fragPath);

    const char* vertSource = vertCode.c_str();
    const char* fragSource = fragCode.c_str();

    vertShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertShader, 1, &vertSource, nullptr);
    glCompileShader(vertShader);

    fragShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragShader, 1, &fragSource, nullptr);
    glCompileShader(fragShader);

    glAttachShader(program, vertShader);
    glAttachShader(program, fragShader);

    glLinkProgram(program);
    glUseProgram(program);

    glDeleteShader(vertShader);
    glDeleteShader(fragShader);
}

void shader::link() { glLinkProgram(program); }

void shader::use() { glUseProgram(program); }

void shader::setInt(const char* uniform, int value)
{
    GLuint uniformLocation = glGetUniformLocation(program, uniform);
    glUniform1i(uniformLocation, value);
}

void shader::setMat4(const char *uniform, glm::mat4 value)
{
    GLuint uniformLocation = glGetUniformLocation(program, uniform);
    glUniformMatrix4fv(uniformLocation, 1, GL_FALSE, glm::value_ptr(value));
}
