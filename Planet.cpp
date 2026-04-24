#include "Planet.hpp"
#define GLM_ENABLE_EXPERIMENTAL 

#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/string_cast.hpp> // Include the necessary header for glm::to_string

Planet::Planet(std::string name, glm::vec3 position, glm::vec3 scale, float mass, float gravity, std::string path) :
	m_name(name), m_position(position), m_scale(scale), m_mass(mass), m_gravity(gravity), m_path(path)
{
	Init();
}

Planet::Planet(std::string name, std::string path) :
	m_name(name), m_position(glm::vec3(0.0f)), m_scale(glm::vec3(1.0f)), m_mass(1.0f), m_gravity(1.0f), m_path(path)
{
	Init();
}

void Planet::Init()
{
	const char* modelPath = m_path.c_str();
	m_model = Model(const_cast<char*>(modelPath));
}

void Planet::SetupOrbitBuffers()
{
	if (orbitVAO != 0) return; // Already setup

	std::vector<glm::vec3> points;
	points.reserve(orbitSegments);

	for (int i = 0; i < orbitSegments; ++i) {
		float theta = 2.0f * glm::pi<float>() * float(i) / float(orbitSegments);
		float x = m_radius * cos(theta);
		float z = m_radius * sin(theta);
		points.emplace_back(x, 0.0f, z);
	}

	glGenVertexArrays(1, &orbitVAO);
	glGenBuffers(1, &orbitVBO);

	glBindVertexArray(orbitVAO);
	glBindBuffer(GL_ARRAY_BUFFER, orbitVBO);
	glBufferData(GL_ARRAY_BUFFER, points.size() * sizeof(glm::vec3), points.data(), GL_STATIC_DRAW);

	glEnableVertexAttribArray(0);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(glm::vec3), (void*)0);

	glBindVertexArray(0);
}

void Planet::Update(Shader& shader, float deltaTime)
{
	shader.Use();

	// Update spin and orbit angles
	m_rotation.y += m_rotationSpeed * deltaTime;
	m_orbitAngle += m_orbitSpeed * deltaTime;

	// Calculate orbit position
	m_radius = glm::length(m_position - m_moveAroundPoint);
	glm::vec3 orbitPos = m_moveAroundPoint;
	if (m_radius > 0.0f) {
		orbitPos.x += m_radius * cos(glm::radians(m_orbitAngle));
		orbitPos.z += m_radius * sin(glm::radians(m_orbitAngle));
	}

	glm::mat4 model = glm::mat4(1.0f);

	model = glm::translate(model, orbitPos);

	// First rotate around Y axis (spin)
	model = glm::rotate(model, glm::radians(m_rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));

	// Then apply fixed tilt (X and Z)
	model = glm::rotate(model, glm::radians(m_rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
	model = glm::rotate(model, glm::radians(m_rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));

	model = glm::scale(model, m_scale);

	shader.SetMat4("model", glm::value_ptr(model));
}



void Planet::Draw(Shader& shader)
{
	m_model.Draw(shader);
}

void Planet::SetPosition(const glm::vec3& position)
{
	m_position = position;
}

void Planet::SetScale(glm::vec3 scale)
{
	m_scale = scale;
}

void Planet::SetRotationSpeed(float speed)
{
	m_rotationSpeed = speed;
}

void Planet::SetMoveAroundPoint(const glm::vec3& point)
{
	m_moveAroundPoint = point;
}

void Planet::SetOrbitSpeed(float speed)
{
	m_orbitSpeed = speed;
}

void Planet::SetMass(float mass)
{
	m_mass = mass;
}

void Planet::SetGravity(float gravity)
{
	m_gravity = gravity;
}

void Planet::SetRotation(const glm::vec3& rotation)
{
	m_rotation = rotation;
}

void Planet::DrawOrbit(Shader& shader)
{
	if (orbitVAO == 0) SetupOrbitBuffers();

	shader.Use();

	// Build model matrix to position the orbit circle at center
	glm::mat4 model = glm::mat4(1.0f);
	model = glm::translate(model, m_moveAroundPoint); // center of orbit
	shader.SetMat4("model", glm::value_ptr(model));

	glBindVertexArray(orbitVAO);
	glDrawArrays(GL_LINE_LOOP, 0, orbitSegments);
	glBindVertexArray(0);
}
