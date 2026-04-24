#define GLM_ENABLE_EXPERIMENTAL 

#include "SolarSystem.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

SolarSystem::SolarSystem()
{

}

SolarSystem::SolarSystem(Camera* cam) : camera(cam)
{

}


void SolarSystem::Render()
{
	shader.Use();

	// view/projection transformations
	glm::mat4 projection = glm::perspective(glm::radians(camera->Zoom), (float)1280 / (float)720, 0.1f, 5000.0f);
	glm::mat4 view = camera->GetViewMatrix();
	shader.SetMat4("projection", glm::value_ptr(projection));
	shader.SetMat4("view", glm::value_ptr(view));

	for (auto& planet : planets) {
		planet.Update(shader, deltaTime);
		planet.Draw(shader);
		planet.DrawOrbit(shader);
	}
}

void SolarSystem::Init(Camera* cam)
{
	camera = cam;

	shader = Shader("simpleshader.vert", "simpleshader.frag");
	lightSourceShader = Shader("lightsourceshader.vert", "lightsourceshader.frag");

	shader.Use();

	float sunRadius = 69.55f; // ~695,500 km / 10,000
	float AU = 15.0f;         // Scaling factor to fit all orbits in the scene

	float earthOrbitSeconds = 20.0f; // Earth completes 1 orbit in 20 seconds

	// Real orbital periods in Earth days
	float sunRotationDays = 27.0f;
	float mercuryOrbitDays = 88.0f;
	float venusOrbitDays = 224.7f;
	float earthOrbitDays = 365.25f;
	float marsOrbitDays = 687.0f;
	float jupiterOrbitDays = 4331.0f;
	float saturnOrbitDays = 10747.0f;
	float uranusOrbitDays = 30589.0f;
	float neptuneOrbitDays = 59800.0f;

	// Scale factor: seconds per Earth day
	float secondsPerDay = earthOrbitSeconds / earthOrbitDays;

	// Sun
	Planet sun = Planet("Sun", "H:/C++/Solar Sytem Simulator/Assets/Models/Sun/sun.gltf");
	sun.SetRotationSpeed(360.0f / (sunRotationDays * secondsPerDay) * 0.2);
	sun.SetScale(glm::vec3(5.0f)); // Large scale for visibility
	sun.SetRotation(glm::vec3(90.0f, 0.0f, 0.0f));
	planets.push_back(sun);

	// Mercury
	Planet mercury = Planet("Mercury", "H:/C++/Solar Sytem Simulator/Assets/Models/Mercury/mercury.gltf");
	mercury.SetPosition(glm::vec3(sunRadius + 0.39f * AU, 0.0f, 0.0f));
	mercury.SetScale(glm::vec3(0.383f)); // 4879/12756
	mercury.SetRotation(glm::vec3(90.0f, 0.0f, 0.03f));
	mercury.SetRotationSpeed(360.0f / 1407.6f);
	mercury.SetOrbitSpeed(360.0f / (mercuryOrbitDays * secondsPerDay)); // degrees per second
	planets.push_back(mercury);

	// Venus
	Planet venus = Planet("Venus", "H:/C++/Solar Sytem Simulator/Assets/Models/Venus/venus.gltf");
	venus.SetPosition(glm::vec3(sunRadius + 0.72f * AU, 0.0f, 0.0f));
	venus.SetScale(glm::vec3(0.949f)); // 12104/12756
	venus.SetRotation(glm::vec3(90.0f, 0.0f, 177.4f));
	venus.SetRotationSpeed(-360.0f / 5832.5f); // Retrograde
	venus.SetOrbitSpeed(360.0f / (venusOrbitDays * secondsPerDay));
	planets.push_back(venus);

	// Earth
	Planet earth = Planet("Earth", "H:/C++/Solar Sytem Simulator/Assets/Models/Earth/Earth 8K.gltf");
	earth.SetPosition(glm::vec3(sunRadius + 1.0f * AU, 0.0f, 0.0f));
	earth.SetScale(glm::vec3(1.0f));
	earth.SetRotation(glm::vec3(0.0f, 0.0f, 23.4f));
	earth.SetRotationSpeed(15.0f); // 360 / 24
	earth.SetOrbitSpeed(360.0f / (earthOrbitDays * secondsPerDay));
	planets.push_back(earth);

	// Mars
	Planet mars = Planet("Mars", "H:/C++/Solar Sytem Simulator/Assets/Models/Mars/mars.gltf");
	mars.SetPosition(glm::vec3(sunRadius + 1.52f * AU, 0.0f, 0.0f));
	mars.SetScale(glm::vec3(0.532f)); // 6792/12756
	mars.SetRotation(glm::vec3(90.0f, 0.0f, 25.2f));
	mars.SetRotationSpeed(360.0f / 24.6f);
	mars.SetOrbitSpeed(360.0f / (marsOrbitDays * secondsPerDay));
	planets.push_back(mars);

	// Jupiter
	Planet jupiter = Planet("Jupiter", "H:/C++/Solar Sytem Simulator/Assets/Models/Jupiter/jupiter.gltf");
	jupiter.SetPosition(glm::vec3(sunRadius + 5.20f * AU, 0.0f, 0.0f));
	jupiter.SetScale(glm::vec3(11.2f)); // 142984/12756
	jupiter.SetRotation(glm::vec3(90.0f, 0.0f, 3.1f));
	jupiter.SetRotationSpeed(360.0f / 9.9f);
	jupiter.SetOrbitSpeed(360.0f / (jupiterOrbitDays * secondsPerDay));
	planets.push_back(jupiter);

	// Saturn
	Planet saturn = Planet("Saturn", "H:/C++/Solar Sytem Simulator/Assets/Models/Saturn/saturn.gltf");
	saturn.SetPosition(glm::vec3(sunRadius + 9.58f * AU, 0.0f, 0.0f));
	saturn.SetScale(glm::vec3(9.45f)); // 120536/12756
	saturn.SetRotation(glm::vec3(90.0f, 0.0f, 26.7f));
	saturn.SetRotationSpeed(360.0f / 10.7f);
	saturn.SetOrbitSpeed(360.0f / (saturnOrbitDays * secondsPerDay));
	planets.push_back(saturn);

	// Uranus
	Planet uranus = Planet("Uranus", "H:/C++/Solar Sytem Simulator/Assets/Models/Uranus/uranus.gltf");
	uranus.SetPosition(glm::vec3(sunRadius + 19.22f * AU, 0.0f, 0.0f));
	uranus.SetScale(glm::vec3(4.0f)); // Slightly reduced for balance
	uranus.SetRotation(glm::vec3(90.0f, 0.0f, 97.8f)); // Almost rolls!
	uranus.SetRotationSpeed(-360.0f / 17.2f); // Retrograde
	uranus.SetOrbitSpeed(360.0f / (uranusOrbitDays * secondsPerDay));
	planets.push_back(uranus);

	// Neptune
	Planet neptune = Planet("Neptune", "H:/C++/Solar Sytem Simulator/Assets/Models/Neptune/neptune.gltf");
	neptune.SetPosition(glm::vec3(sunRadius + 30.05f * AU, 0.0f, 0.0f));
	neptune.SetScale(glm::vec3(3.88f)); // 49528/12756
	neptune.SetRotation(glm::vec3(90.0f, 0.0f, 28.3f));
	neptune.SetRotationSpeed(360.0f / 16.1f);
	neptune.SetOrbitSpeed(360.0f / (neptuneOrbitDays * secondsPerDay));
	planets.push_back(neptune);

	for (auto& planet : planets) {
		std::cout << "Orbit Speed: " << planet.GetOrbitSpeed() << std::endl;
	}
}

