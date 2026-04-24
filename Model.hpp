#pragma once
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <vector>
#include <string>
#include <assimp/Importer.hpp>
#include <glm/glm.hpp>

#include "stb_image.h"
#include "Shader.hpp"
#include "Mesh.hpp"


class Model
{
public:
	// model data 
	std::vector<Texture> textures_loaded;	// stores all the textures loaded so far, optimization to make sure textures aren't loaded more than once.
	std::vector<Mesh>    meshes;
	std::string directory;
	bool gammaCorrection = false;

	Model() = default;
	Model(char* path);
	void Draw(Shader& shader);

private:
	void LoadModel(std::string path);
	void ProcessNode(aiNode* node, const aiScene* scene);
	Mesh ProcessMesh(aiMesh* mesh, const aiScene* scene);
	std::vector<Texture> LoadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName, const aiScene* scene);
	int TextureFromFile(const char* path, const std::string& directory, bool gamma = false);
};



