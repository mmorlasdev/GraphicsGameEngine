#include "Components/transform_cmp.hpp"
#include "GL/glew.h"
#include "Renderer/assimp_mesh.hpp"
#include <iostream>
#include <stb_image.h>


Assimp_Mesh::Assimp_Mesh(std::vector<Vertex> vertices, std::vector<unsigned int> indices, std::vector<Texture> textures, bool bool_setup) {
    this->vertices_ = vertices;
    this->indices_ = indices;
    this->textures_= textures;
    if(bool_setup)
    setupMesh();
}

void Assimp_Mesh::setupMesh()
{
    glGenVertexArrays(1, &VAO_);
    glGenBuffers(1, &VBO_);
    glGenBuffers(1, &EBO_);

    glBindVertexArray(VAO_);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_);

    glBufferData(GL_ARRAY_BUFFER, vertices_.size() * sizeof(Vertex), &vertices_[0], GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices_.size() * sizeof(unsigned int),
        &indices_[0], GL_STATIC_DRAW);

    // vertex positions
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    // vertex normals
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal_));
    // vertex texture coords
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords_));

    glBindVertexArray(0);
}


Assimp_Mesh Assimp_Model::processMesh(aiMesh* mesh, const aiScene* scene, bool bool_setup)
{
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::vector<Texture> textures;

    for (unsigned int i = 0; i < mesh->mNumVertices; i++)
    {
        Vertex vertex;

        glm::vec3 auxVec;

        auxVec.x = mesh->mVertices[i].x;
        auxVec.y = mesh->mVertices[i].y;
        auxVec.z = mesh->mVertices[i].z;
        vertex.Position_ = auxVec;
        auxVec.x = mesh->mNormals[i].x;
        auxVec.y = mesh->mNormals[i].y;
        auxVec.z = mesh->mNormals[i].z;
        vertex.Normal_ = auxVec;

        vertex.TexCoords_ = (mesh->mTextureCoords[0]) ? glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y) :
            glm::vec2(0.0f, 0.0f);
        // process vertex positions, normals and texture coordinates

        vertices.push_back(vertex);
    }
    // process indices

    // process material
    if (mesh->mMaterialIndex >= 0 && bool_setup)
    {
        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
        std::vector<Texture> diffuseMaps = loadMaterialTextures(material,
            aiTextureType_DIFFUSE, TextureType::texture_diffuse);
        textures.insert(textures.end(), diffuseMaps.begin(), diffuseMaps.end());
        std::vector<Texture> specularMaps = loadMaterialTextures(material,
            aiTextureType_SPECULAR, TextureType::texture_specular);
        textures.insert(textures.end(), specularMaps.begin(), specularMaps.end());
    }

    for (unsigned int i = 0; i < mesh->mNumFaces; i++)
    {
        aiFace face = mesh->mFaces[i];
        // retrieve all indices of the face and store them in the indices vector
        for (unsigned int j = 0; j < face.mNumIndices; j++)
            indices.push_back(face.mIndices[j]);
    }

    return Assimp_Mesh(vertices, indices, textures, bool_setup);
}

Assimp_Model::Assimp_Model(Assimp_Model&& other)  noexcept
{
    meshes_ = other.meshes_;
    textures_loaded_ = other.textures_loaded_;
    directory_ = other.directory_;
    n_meshes = other.n_meshes;
}

Assimp_Model& Assimp_Model::operator=(Assimp_Model&& other) noexcept
{
    if (this != &other)
    {
        meshes_ = other.meshes_;
        textures_loaded_ = other.textures_loaded_;
        directory_ = other.directory_;
        n_meshes = other.n_meshes;
    }
    return *this;
}

std::vector<Texture> Assimp_Model::loadMaterialTextures(aiMaterial* mat, aiTextureType type, TextureType typeName)
{

    std::vector<Texture> textures;
    for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
    {
        aiString str;
        mat->GetTexture(type, i, &str);
        bool skip = false;
        for (unsigned int j = 0; j < textures_loaded_.size(); j++)
        {
            if (std::strcmp(textures_loaded_[j].path_.data(), str.C_Str()) == 0)
            {
                textures.push_back(textures_loaded_[j]);
                skip = true;
                break;
            }
        }
        if (!skip)
        {   // if texture hasn't been loaded already, load it
            Texture texture(str.C_Str(), directory_);
            texture.type_ = typeName;
            texture.path_ = str.C_Str();
            textures.push_back(texture);
            textures_loaded_.push_back(texture); // add to loaded textures
        }
    }
    return textures;
}

std::optional<Assimp_Model> Assimp_Model::make(const std::string& path, bool bool_setup)
{
    Assimp_Model model;
    if (model.loadModel(path, bool_setup)) {
       
        return std::move(model);
    }
    else {
        return std::nullopt;
    }
}

std::vector<Assimp_Mesh> Assimp_Model::getMeshes() {
    return meshes_;
}
bool Assimp_Model::loadModel(const std::string& path, bool bool_setup)
{
    Assimp::Importer import;
    const aiScene* scene = import.ReadFile(path.data(), aiProcess_Triangulate |
        aiProcess_FlipUVs |
        aiProcess_ImproveCacheLocality |
        aiProcess_PreTransformVertices |
        aiProcess_JoinIdenticalVertices |
        aiProcess_GenNormals |
        aiProcess_OptimizeMeshes |
        aiProcess_FixInfacingNormals |
        aiProcess_GenUVCoords);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
        return false;
    }
    directory_ = path.substr(0, path.find_last_of('/'));

    processNode(scene->mRootNode, scene, bool_setup);
    n_meshes = static_cast<int>(meshes_.size());
    return true;
}

void Assimp_Model::processNode(aiNode* node, const aiScene* scene, bool bool_setup)
{
    // process all the node's meshes (if any)
    for (unsigned int i = 0; i < node->mNumMeshes; i++)
    {
        aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
        meshes_.push_back(processMesh(mesh, scene, bool_setup));
    }
    // then do the same for each of its children
    for (unsigned int i = 0; i < node->mNumChildren; i++)
    {
        processNode(node->mChildren[i], scene, bool_setup);
    }
}

