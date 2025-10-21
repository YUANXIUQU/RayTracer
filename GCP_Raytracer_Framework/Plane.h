#pragma once
#include <GLM/glm.hpp>
#include "Ray.h"
#include "Ray Tracer.h"
#include "math.h"
#include "Object.h"

class Plane : public Object
{
private:
	glm::vec3 Position;
	glm::vec3 Normal;
	glm::vec3 Color;
public:
	Plane(glm::vec3 _p, glm::vec3 _c,glm::vec3 _n);
	float isIntersect(Ray ray);

	glm::vec3 Shade(glm::vec3 intsec, RayTracer* tracer);
};
