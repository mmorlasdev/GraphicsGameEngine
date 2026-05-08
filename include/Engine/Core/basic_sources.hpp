#pragma once

#include <vector> 
#include <memory>
#include "./Renderer/assimp_mesh.hpp"
#include "./Renderer/texture.hpp"
#include "Renderer/program.hpp"


class Basic_Source {
public:
    static void InitBasicSources();
    static std::shared_ptr<Assimp_Model> get_cube();
    static std::shared_ptr<Assimp_Model> get_sphere();

private:

    Basic_Source();
public:
    static std::map<std::string, std::shared_ptr<Assimp_Model>> basic_meshes;
    std::shared_ptr<Texture> deffault_texture;
	static std::shared_ptr<Program> base_shader ;
	static std::shared_ptr<Program> base_deferred;
};
