#include "engine/camera.hpp"

void camera::init(glm::vec3 position, int screenX, int screenY)
{
    x = screenX;
    y = screenY;

    aspect = static_cast<float>(x) / static_cast<float>(y);

    pos = position;

    direction = glm::normalize(pos - target);

    right = glm::normalize(glm::cross(upAxis, direction));
    up = glm::cross(direction, right);

    projection = glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
    view = glm::lookAt(pos, pos + frontAxis, upAxis);
}

void camera::update(window& w, shader& s, input& i)
{
    // set up delta time
    currentFrame = static_cast<float>(glfwGetTime());
    deltaTime = currentFrame - lastFrame;
    lastFrame = currentFrame;

    float camSpeed = 10.0f * deltaTime;

    // camera movement
    if(i.isKeyPressed(GLFW_KEY_W)) { pos += frontAxis                                     * camSpeed; } // move forwards
    if(i.isKeyPressed(GLFW_KEY_A)) { pos -= glm::normalize(glm::cross(frontAxis, upAxis)) * camSpeed; } // move left
    if(i.isKeyPressed(GLFW_KEY_S)) { pos -= frontAxis                                     * camSpeed; } // move backwards
    if(i.isKeyPressed(GLFW_KEY_D)) { pos += glm::normalize(glm::cross(frontAxis, upAxis)) * camSpeed; } // move right

    // rotate camera if right mouse button is pressed
    if(i.mouseButtonPress(GLFW_MOUSE_BUTTON_2))
    {   
        // reset mouse offset on initial click
        // to prevent the camera from jumping
        i.resetMouseOffset();

        // disable cursor
        glfwSetInputMode(w.getWindow(), GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
    else if (i.isMouseButtonPressed(GLFW_MOUSE_BUTTON_2))
    {
        glm::vec2 mouseOffset = i.getMouseOffset();
        yaw   += mouseOffset.x * camSens;
        pitch += mouseOffset.y * camSens;

        // prevent camera from moving too far up/down
        if (pitch >  89.0f) pitch =  89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        // keep camera yaw between -360 and +360 degrees
        if (yaw >  360.0f)   yaw  -= 360.0f;
        if (yaw < -360.0f)   yaw  += 360.0f;

        direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        direction.y = sin(glm::radians(pitch));
        direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        frontAxis   = glm::normalize(direction);
    } 
    else { glfwSetInputMode(w.getWindow(), GLFW_CURSOR, GLFW_CURSOR_NORMAL); /* re-enable cursor */ }

    right = glm::normalize(glm::cross(upAxis, direction));
    up = glm::cross(direction, right);

    projection = glm::perspective(glm::radians(fov), aspect, nearPlane, farPlane);
    view = glm::lookAt(pos, pos + frontAxis, upAxis);

    glm::mat4 camMatrix = projection * view;
    s.setMat4("camera", camMatrix);
}
