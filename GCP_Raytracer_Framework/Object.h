#pragma once
#include <GLM/glm.hpp>
#include "Ray.h"
#include "math.h"

class RayTracer;

class Object {
public:
    virtual float isIntersect(Ray ray);
    virtual glm::vec3 Shade(glm::vec3 point,RayTracer* tracer);
    virtual ~Object();
};