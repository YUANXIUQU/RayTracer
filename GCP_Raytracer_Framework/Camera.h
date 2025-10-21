#pragma once
#include <GLM/glm.hpp>
#include "Ray.h"
class Camera
{
public:
    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;
    glm::mat4 invViewProj;

    Ray GetRay(glm::ivec2 windowSize)
    {
        float width = 640.0f;
        float height = 480.0f;
        float Xndc = (windowSize.x / width) * 2 - 1;
        float Yndc = (windowSize.y / height) * 2 - 1;

        float aspect = width / height;
        float fov = glm::tan(glm::radians(45.0f) / 2.0f);

        float x_cam = Xndc * aspect * fov;
        float y_cam = Yndc * fov;

        Ray r;
        r.Origin = glm::vec3(0,0,0);
        r.Direction = glm::normalize(glm::vec3(x_cam, y_cam, -1));
        return r;
    }
};
