#include "GCP_GFX_Framework.h"
#include <memory>

#include "Ray Tracer.h"
#include "Camera.h"
#include "Plane.h"
#include "Sphere.h"


int main(int argc, char* argv[])
{
	// Set window size
	glm::ivec2 winSize(640, 480);

	// This will handle rendering to screen
	GCP_Framework _myFramework;

	// Initialises SDL and OpenGL and sets up a framebuffer
	if (!_myFramework.Init(winSize))
	{
		return -1;
	}

	auto sphere1 = std::make_shared<Sphere>(glm::vec3(-10, -3, -35), 7.0f, glm::vec3(1, 0, 0),0.0f);
	auto sphere2 = std::make_shared<Sphere>(glm::vec3(0, -5, -40), 5.0f, glm::vec3(0, 1, 0),0.0f);
	auto plane1 = std::make_shared<Plane>(glm::vec3(0, -10, 0), glm::vec3(1,0.5,0.7), glm::vec3(0, 1, 0));
	Camera camera;
	RayTracer ray_tracer;
	ray_tracer.addObject(sphere1);
	ray_tracer.addObject(sphere2);
	ray_tracer.addObject(plane1);

	for (int y = 0; y < winSize.y; ++y)
	{
		for (int x = 0; x < winSize.x; ++x)
		{
			Ray ray = camera.GetRay(glm::ivec2(x, y));
			glm::vec3 color = ray_tracer.TraceRay(ray);
			_myFramework.DrawPixel(glm::ivec2(x, y), color);
		}
	}



	//// Preparing a position to draw a pixel
	//glm::ivec2 pixelPosition = winSize / 2;

	//// Preparing a colour to draw
	//// Colours are RGB, each value ranges between 0 and 1
	//glm::vec3 pixelColour(1, 0, 0);


	//// Sets all pixels the same colour
	//_myFramework.SetAllPixels( glm::vec3(0.1f,0.1f,0.3f) );

	//// Draws a single pixel
	//_myFramework.DrawPixel(pixelPosition, pixelColour);


	// Pushes the framebuffer to OpenGL and renders to screen
	// Also contains an event loop that keeps the window going until it's closed
	_myFramework.ShowAndHold();
	return 0;


}
