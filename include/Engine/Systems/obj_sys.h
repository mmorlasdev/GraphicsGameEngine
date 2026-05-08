#pragma once

#include "./Renderer/assimp_mesh.hpp"
#include "Core/engine.hpp"
#include "Components/material_obj_cmp.hpp"



class ObjSystem
{
public:

	ObjSystem(const std::string& path, Engine& engine, std::string name = "Object", size_t parentId = 0, KObjectType sceneType = KObjectType::none,  bool bool_setup = true);
	ObjSystem(Assimp_Model& model,Engine& engine,std::string name="Object");
	std::vector<size_t> GetChildrens() { return childrens; };
	size_t GetObjId();
private:
	size_t id_;
	Engine* engine_;
	std::vector<size_t> childrens;
};


//HACER BUCLI EN EL WHILE Y CUANDO DEVUELVA QUE EL FUTURO ES CORRECTO ACCEDER CON EL ID Y HACERLE UN SETUPMESH



