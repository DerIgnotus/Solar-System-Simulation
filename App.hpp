#pragma once
#include "Camera.hpp"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include "stb_image.h"
#include <iostream>
#include "Shader.hpp"
#include "SolarSystem.hpp"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

class App
{
public:
	App();
	~App() = default;
	void Run();
	void Init();
	void Update();
	void Render();
	void Cleanup();

	Camera camera;
	float lastX = SCREEN_WIDTH / 2.0f;
	float lastY = SCREEN_HEIGHT / 2.0f;
	bool firstMouse = true;

private:
	void InitWindow();
	void processInput(GLFWwindow* window);
	unsigned int loadTexture(const char* path);
	unsigned int loadCubemap(std::vector<std::string> faces);
	void InitSkybox();
	void InitImGui();

	const unsigned int SCREEN_WIDTH = 1280;
	const unsigned int SCREEN_HEIGHT = 720;

	float deltaTime = 0.0f;	// Time between current frame and last frame
	float lastFrame = 0.0f; // Time of last frame

	GLFWwindow* window;
	SolarSystem solarSystem;

	unsigned int skyboxVAO, skyboxVBO;

	Shader skyboxShader;
	unsigned int cubemapTexture;
};

