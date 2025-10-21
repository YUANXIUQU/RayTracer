#include "Object.h"

float Object::isIntersect(Ray ray)
{
    return -1.0f;
}

glm::vec3 Object::Shade(glm::vec3 point, RayTracer* tracer)
{
    return glm::vec3(0, 0, 0);
}


Object::~Object() {}
