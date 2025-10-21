#include "Ray Tracer.h"

void RayTracer::addObject(std::shared_ptr<Object> object)
{
	objects.push_back(object);
}

bool RayTracer::ShadowRayIntersect(Ray& shadow_ray)
{
	glm::vec3 lightPos = glm::vec3(-30, 10, 10);
	float lightDist = glm::length(lightPos - shadow_ray.Origin);
	for (size_t i = 0; i < objects.size(); ++i)
	{
		float t = objects[i]->isIntersect(shadow_ray);
		if (t > 0.001f)
		{
			return true;
		}
	}
	return false;
}

glm::vec3 RayTracer::TraceRay(Ray& ray)
{
	float closestT = 0.0f;
	bool hasHit = false;
	glm::vec3 closestIntersection(0.0f);
	std::shared_ptr<Object> hitObject = nullptr;
	for (size_t i = 0; i < objects.size(); ++i)
	{
		float t = objects[i]->isIntersect(ray);
		if (t != -1)
		{
			glm::vec3 intersection = ray.Origin + t * ray.Direction;
			float distance = glm::length(intersection - ray.Origin);
			if (!hasHit || distance < closestT)
			{
				hitObject = objects[i];
				closestT = distance;
				closestIntersection = intersection;
				hasHit = true;
			}
		}
	}

	if (!hasHit)
	{
		return glm::vec3(0.8,0.5,0.5); //if not hit return black
	}
	return hitObject->Shade(closestIntersection, this);
}