#pragma once  
#include <glm/glm.hpp>  
#include "Model.hpp"

class Planet
{
public:
	// Fixed constructor syntax with proper initialization list  
	Planet(std::string name = "Default Planet", glm::vec3 position = glm::vec3(0.0f), glm::vec3 scale = glm::vec3(1.0f), float mass = 0.0f, float gravity = 0.0f, std::string path = "");
	Planet(std::string name, std::string path);

	void Update(Shader& shader, float deltaTime);
	void Draw(Shader& shader);
	void SetPosition(const glm::vec3& position); // Set the position of the planet
	void SetScale(glm::vec3 scale); // Set the scale of the planet
	void SetRotationSpeed(float speed); // Set the rotation speed of the planet
	void SetMoveAroundPoint(const glm::vec3& point); // Set the point around which the planet moves
	void SetOrbitSpeed(float speed); // Set the orbit speed of the planet
	void SetMass(float mass); // Set the mass of the planet
	void SetGravity(float gravity); // Set the gravitational force exerted by the planet
	void SetRotation(const glm::vec3& rotation); // Set the rotation of the planet
	float GetOrbitSpeed() const { return m_orbitSpeed; }; // Get the orbit speed of the planet
	void DrawOrbit(Shader& shader); // Draw the orbit of the planet

private:
	void Init();

	std::string m_name; // Name of the planet
	glm::vec3 m_position; // Position of the planet in 3D space  
	glm::vec3 m_scale; // Scale of the planet in 3D space
	glm::vec3 m_rotation = glm::vec3(0.0f);
	float m_rotationSpeed; // Speed of rotation around its own axis
	float m_mass;          // Mass of the planet  
	float m_gravity;
	float m_orbitSpeed;
	std::string m_path; // Path to the model file for the planet

	glm::vec3 m_moveAroundPoint = glm::vec3(0.0f); // Point around which the planet moves

	Model m_model; // Model representing the planet in the scene

	float m_orbitAngle = 0.0f; // Add this

	float m_radius = 0.0f; // Radius of the planet for orbit calculations

	unsigned int orbitVAO = 0;
	unsigned int orbitVBO = 0;
	const int orbitSegments = 100;

	void SetupOrbitBuffers();
};
