#pragma once
#include <memory>
#include <GLM/glm.hpp>
#include "Ray.h"
#include "Object.h"
#include <vector>


class RayTracer
{
private:
	std::vector<std::shared_ptr<Object>> objects;
public:
	void addObject(std::shared_ptr<Object> object);
	bool ShadowRayIntersect(Ray& shadow_ray);
	glm::vec3 TraceRay(Ray& ray);

};