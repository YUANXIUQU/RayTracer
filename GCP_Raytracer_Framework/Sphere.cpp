#include "Sphere.h"
#include <iostream>

Sphere::Sphere(glm::vec3 _p, float _r, glm::vec3 _c) :Position(_p), Radius(_r), Color(_c)
{}

Sphere::Sphere(glm::vec3 _p, float _r, glm::vec3 _c, float reflection) :Position(_p), Radius(_r), Color(_c),
reflection(0.0f)
{}
float Sphere::isIntersect(Ray ray)
{
	float a = glm::dot(ray.Direction, ray.Direction);
	float b = 2 * glm::dot(ray.Direction, ray.Origin - Position);
	float c = glm::dot(ray.Origin - Position, ray.Origin - Position) - glm::pow(Radius, 2);

	float discriminant = b * b - 4 * a * c;
	if (discriminant < 0)
	{
		return -1;
	}
	float x1 = (-b + glm::sqrt(discriminant)) / (2 * a);
	float x2 = (-b - glm::sqrt(discriminant)) / (2 * a);
	float x = 0;
	if (x1 > 0 && x2 > 0)
	{
		x = glm::min(x1, x2);

	}
	else if (x1 > 0)
	{
		x = x1;
	}
	else if (x2 > 0)
	{
		x = x2;
	}
	if (x < 0)
	{
		return -1;
	}

	//interscetion exist
	return x;
}

glm::vec3 Sphere::Shade(glm::vec3 intsec, RayTracer* tracer)
{
	/*if (depth > 3) {
		return glm::vec3(0);
	}*/
	glm::vec3 color = glm::vec3(0);

	glm::vec3 lightColor = glm::vec3(1, 1, 1);
	glm::vec3 lightPos = glm::vec3(-20, 10, 10);
	glm::vec3 normal = getNormal(intsec);
	glm::vec3 lightDir = glm::normalize(lightPos - intsec);

	Ray shadow_ray;
	shadow_ray.Origin = intsec+normal*0.01f;
	shadow_ray.Direction = lightDir;


	if (!tracer->ShadowRayIntersect(shadow_ray))
	{
		//diffuse
		glm::vec3 diffuse = Color * glm::max(glm::dot(normal, lightDir), 0.0f);
		color += diffuse;
		//specular
		glm::vec3 viewDir = glm::normalize(glm::vec3(0) - intsec);
		glm::vec3 reflectDir = glm::reflect(-lightDir, normal);


		float Delta = glm::dot(viewDir, reflectDir);
		if (Delta > 0)
		{
			float specular = std::pow(Delta, 50);
			color += specular;
		}
	}

	glm::vec3 ambient = 0.3f * Color;
	color += ambient;
	/*if (reflection > 0.0f)
	{
		Ray reflectionRay;
		glm::vec3 reflectDir = ray.Direction - 2 * glm::dot(ray.Direction, intsec) * intsec;
		reflectionRay.Origin = intsec + normal * 0.01f;
		reflectionRay.Direction = glm::normalize(reflectDir);
		glm::vec3 reflectColor = tracer->TraceRay(reflectionRay, depth + 1);
		color = glm::mix(color, reflectColor, 0.4f);
	}*/

	return color;
}

glm::vec3 Sphere::getNormal(glm::vec3& point)
{
	return glm::normalize(point - Position);
}