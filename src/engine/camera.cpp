#include "camera.hpp"

camera::camera(GLFWwindow* window, shader &shader) : w(window), s(shader) {}

void camera::init(glm::vec3 position, int screenX, int screenY)
{
    x = screenX;
    y = screenY;

    pos = position;

    direction = glm::normalize(pos - target);

    right = glm::normalize(glm::cross(upAxis, direction));
    up = glm::cross(direction, right);

    projection = glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
    view = glm::lookAt(pos, pos + frontAxis, upAxis);
}

void camera::update()
{
    currentFrame = static_cast<float>(glfwGetTime());
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    float camSpeed = 10.0f * deltaTime;

    inpt.process(w);

    if(inpt.isKeyPressed(GLFW_KEY_W)) { pos += frontAxis                                     * camSpeed; }
    if(inpt.isKeyPressed(GLFW_KEY_A)) { pos -= glm::normalize(glm::cross(frontAxis, upAxis)) * camSpeed; }
    if(inpt.isKeyPressed(GLFW_KEY_S)) { pos -= frontAxis                                     * camSpeed; }
    if(inpt.isKeyPressed(GLFW_KEY_D)) { pos += glm::normalize(glm::cross(frontAxis, upAxis)) * camSpeed; }

    if(inpt.isMouseButtonPressed(GLFW_MOUSE_BUTTON_2))
    {   
        if(initPress)
        {
            initPress = false;
            inpt.resetMouseOffset();
            glfwSetInputMode(w, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            return;
        }

        glm::vec2 mouseOffset = inpt.getMouseOffset();
        yaw   += mouseOffset.x * camSens;
        pitch += mouseOffset.y * camSens;

        if (pitch >  89.0f) pitch =  89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        if (yaw >  360.0f)   yaw  -= 360.0f;
        if (yaw < -360.0f)   yaw  += 360.0f;

        direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        direction.y = sin(glm::radians(pitch));
        direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        frontAxis   = glm::normalize(direction);
    }
    else { glfwSetInputMode(w, GLFW_CURSOR, GLFW_CURSOR_NORMAL); initPress = true; }

    right = glm::normalize(glm::cross(upAxis, direction));
    up = glm::cross(direction, right);

    projection = glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
    view = glm::lookAt(pos, pos + frontAxis, upAxis);

    glm::mat4 camMatrix = projection * view;
    s.setMat4("camera", camMatrix);
}
