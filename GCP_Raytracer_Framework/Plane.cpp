#include "Plane.h"
#include <iostream>

Plane::Plane(glm::vec3 _p, glm::vec3 _c, glm::vec3 _n) :
	Position(_p), Color(_c), Normal(_n)
{}

float Plane::isIntersect(Ray ray)
{
	float denom = glm::dot(Normal, ray.Direction);
	float t = 0;
	if (denom != 0)
	{
		t = -glm::dot(Normal, (ray.Origin - Position))/denom; //has itersection
		t = t > 0 ? t : -1;
	}
	else
	{
		t = -1; // parallel
	}
	
	return t;
}

glm::vec3 Plane::Shade(glm::vec3 intersection, RayTracer* tracer)
{
	glm::vec3 color = glm::vec3(0);

	glm::vec3 lightColor = glm::vec3(1, 1, 1);
	glm::vec3 lightPos = glm::vec3(-20, 10, 10);
	glm::vec3 lightDir = glm::normalize(lightPos - intersection);

	Ray shadow_ray;
	shadow_ray.Origin = intersection + Normal * 0.01f;
	shadow_ray.Direction = lightDir;


	if (!tracer->ShadowRayIntersect(shadow_ray))
	{
		//diffuse
		glm::vec3 diffuse = Color * glm::max(glm::dot(Normal, lightDir), 0.0f);
		color += diffuse;
	}

	glm::vec3 ambient = 0.3f * Color;

	return color + ambient;
}