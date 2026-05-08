#pragma once
#include "glm/glm.hpp"
#include "assimp/Importer.hpp"
#include "assimp/scene.h"
#include "assimp/postprocess.h"
#include <vector> 
#include <string>
#include <memory>

enum class TextureType {
    texture_diffuse, texture_specular
};

class Texture {
public:
    Texture(const char* path, const std::string& directory);
    Texture(uint64_t id);


//private:
    unsigned int id_;
    TextureType type_;
    std::string path_;
};
