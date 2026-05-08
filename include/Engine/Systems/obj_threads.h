#pragma once

#include "./Renderer/assimp_mesh.hpp"
#include "Core/engine.hpp"
#include "Components/material_obj_cmp.hpp"


class ObjThread
{
public:
	ObjThread(JobsSystem* js, Engine& engine);
	void makeObj(const std::string& path, const std::string& name);
	void UpdateModel(Assimp_Model& mymodel, const std::string& name);
	void checkFutures();
	size_t GetObjId();
	std::map<std::string, std::future<std::optional<Assimp_Model>>> futureModels;
	std::map<std::string,size_t> entitiesMap;

private:
	size_t id_;
	Engine* engine_;
	JobsSystem* js_;

};


