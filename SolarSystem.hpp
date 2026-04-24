#pragma once
#define GLM_ENABLE_EXPERIMENTAL 


#include "Planet.hpp"
#include "Shader.hpp"
#include <vector>
#include "Camera.hpp"


class SolarSystem
{
public:
	SolarSystem();
	SolarSystem(Camera* cam);

	void Init(Camera* cam);
	void Run();
	void Render();

	float deltaTime = 0.0f;

private:
	std::vector<Planet> planets;

	Shader shader;
	Shader lightSourceShader;

	Camera* camera;
};

