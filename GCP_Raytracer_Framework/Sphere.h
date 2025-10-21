#pragma once
#include <GLM/glm.hpp>
#include "Ray.h"
#include "Ray Tracer.h"
#include "math.h"
#include "Object.h"

class Sphere : public Object
{
private:
	glm::vec3 Position;
	float Radius;
	glm::vec3 Color;
	float reflection;
public:
	Sphere(glm::vec3 _p, float _r, glm::vec3 _c);
	Sphere(glm::vec3 _p, float _r, glm::vec3 _c,float reflection);
	float isIntersect(Ray ray);

	glm::vec3 Shade(glm::vec3 intsec, RayTracer* tracer);
	glm::vec3 getNormal(glm::vec3& point);

};