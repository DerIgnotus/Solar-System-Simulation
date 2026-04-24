#pragma once
#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <glm/glm.hpp>

class Shader
{
public:
	Shader() = default;
	Shader(const char* vertexPath, const char* fragmentPath);
	void Use() const;
	void SetFloat(const std::string& name, float value) const;
	void SetVec2(const std::string& name, float x, float y) const;
	void SetMat4(const std::string& name, const float* value) const;
	void SetInt(const std::string& name, int value) const;
	void SetVec3(const std::string& name, float x, float y, float z) const;
	void SetVec3(const std::string& name, const glm::vec3& value) const;
	int GetID() const { return ID; }

private:
	unsigned int ID;
};

