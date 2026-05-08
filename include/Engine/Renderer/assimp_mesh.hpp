#pragma once
#include "assimp/Importer.hpp"
#include "assimp/scene.h"
#include <vector> 
#include <string>
#include "Core/engine.hpp"
#include "Renderer/texture.hpp"
#include "Components/vertex.hpp"

class Assimp_Mesh {
public:
    // mesh data
    std::vector<Vertex>       vertices_;
    std::vector<unsigned int> indices_;
    std::vector<Texture>     textures_;

    Assimp_Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures, bool bool_setup);
    //Assimp_Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices);

    unsigned int VAO_, VBO_, EBO_;
    void setupMesh();
private:
    //  render data

};

class Assimp_Model {
public:
    static std::optional <Assimp_Model> make(const std::string& path, bool bool_setup = true);
    int getMeshCount() { return n_meshes; }
    //void Draw(/*Shader& shader*/);
    std::vector<Assimp_Mesh> getMeshes();
    Assimp_Model(Assimp_Model&& other) noexcept;
    Assimp_Model& operator=(Assimp_Model&& other) noexcept;
private:
    // model data
    Assimp_Model() = default;

    bool loadModel(const std::string& path, bool bool_setup);
    std::vector<Assimp_Mesh> meshes_;
    std::vector<Texture> textures_loaded_;
    std::string directory_;
    //unsigned int TextureFromFile(const char* path, const std::string& directory);

    void processNode(aiNode* node, const aiScene* scene, bool bool_setup);
    Assimp_Mesh processMesh(aiMesh* mesh, const aiScene* scene, bool bool_setup);
    std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type,
        TextureType typeName);
    int n_meshes;
};
