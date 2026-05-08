#include "Systems/obj_sys.h"
#include "Core/basic_sources.hpp"
#include "Components/render_cmp.hpp"
#include "Components/transform_cmp.hpp"

//Crear funcion en engine que devuelva futuro a objsys

ObjSystem::ObjSystem(const std::string& path, Engine& engine, std::string name, size_t parentId, KObjectType sceneType, bool bool_setup) {
	engine_ = &engine;
	auto opt_model = Assimp_Model::make(path, bool_setup);
	Assimp_Model* myModel;
	if (Basic_Source::basic_meshes.contains(path)) {
		myModel = Basic_Source::basic_meshes[path].get();
	}
	else {
		if (!opt_model.has_value()) {
			myModel = Basic_Source::get_cube().get();
		}
		else {
			Basic_Source::basic_meshes[path] = std::make_shared<Assimp_Model>(std::move(opt_model.value()));
			myModel = Basic_Source::basic_meshes[path].get();
		}
	}
	
	if (myModel->getMeshCount() > 1)
	{
		transform_component parent_transform;
		parent_transform.position = { 0.0f, 0.0f,0.0f };
		parent_transform.scale = { 1.0f,1.0f ,1.0f };
		parent_transform.rotation = { 0.0f,0.0f ,0.0f };
		size_t parent = 0;
		if (parentId != 0) {
			parent_transform.parent_id = parentId;

			 parent = engine.GetComponentManager()->new_entity(true, name, KObjectType::child);
		}
		else
		{
			 parent = engine.GetComponentManager()->new_entity(true, name, KObjectType::parent);

		}

		engine.GetComponentManager()->set_component<transform_component>(parent, parent_transform);
		int count = 0;

		for (auto& myMesh : myModel->getMeshes()) {
			render_component tmp_render_cmp;
			tmp_render_cmp.meshData = std::make_shared<Assimp_Mesh>(myMesh);

			transform_component tmp_transform_cmp;
			tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
			tmp_transform_cmp.scale = { 1.0f,1.0f ,1.0f };
			tmp_transform_cmp.rotation = { 0.0f,0.0f ,0.0f };
			tmp_transform_cmp.parent_id = parent;

			std::string child = name + " " + std::to_string(count);
			count++;

			auto entity = engine.GetComponentManager()->new_entity(true, child, KObjectType::child);
			childrens.push_back(entity);
			if (myMesh.textures_.size() == 0) {
				material_cmp tmp_mat_cmp;
				Texture deffault("errorText.jpg", "../../assets/");
				deffault.type_ = TextureType::texture_diffuse;
				tmp_mat_cmp.textures_.push_back(deffault);
				engine.GetComponentManager()->set_component<material_cmp>(entity, tmp_mat_cmp);

			}
			else {

				material_cmp tmp_mat_cmp;
				tmp_mat_cmp.textures_ = myMesh.textures_;
				engine.GetComponentManager()->set_component<material_cmp>(entity, tmp_mat_cmp);
			}
			engine.GetComponentManager()->set_component<transform_component>(entity, tmp_transform_cmp);
			engine.GetComponentManager()->set_component<render_component>(entity, tmp_render_cmp);

		}
		id_ = parent;

		
	}
	else
	{
		for (auto& myMesh : myModel->getMeshes()) {
			transform_component tmp_transform_cmp;
			render_component tmp_render_cmp;
			tmp_render_cmp.meshData = std::make_shared<Assimp_Mesh>(myMesh);
			tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
			tmp_transform_cmp.scale = { 1.0f,1.0f ,1.0f };
			tmp_transform_cmp.rotation = { 0.0f,0.0f ,0.0f };
			tmp_transform_cmp.parent_id = parentId;
			auto obj_entity = engine.GetComponentManager()->new_entity(true, name, sceneType);


			if (myMesh.textures_.size() == 0) {
				material_cmp tmp_mat_cmp;
				Texture deffault("errorText.jpg", "../../assets/");
				deffault.type_ = TextureType::texture_diffuse;
				tmp_mat_cmp.textures_.push_back(deffault);
				engine.GetComponentManager()->set_component<material_cmp>(obj_entity, tmp_mat_cmp);

			}
			else {

				material_cmp tmp_mat_cmp;
				tmp_mat_cmp.textures_ = myMesh.textures_;
				engine.GetComponentManager()->set_component<material_cmp>(obj_entity, tmp_mat_cmp);
			}
			engine.GetComponentManager()->set_component<transform_component>(obj_entity, tmp_transform_cmp);
			engine.GetComponentManager()->set_component<render_component>(obj_entity, tmp_render_cmp);

			id_ = obj_entity;
		}
	}

	
}

ObjSystem::ObjSystem(Assimp_Model& model, Engine& engine, std::string name)
{
	engine_ = &engine;


	if (model.getMeshCount() > 1)
	{
		transform_component parent_transform;
		parent_transform.position = { 0.0f, 0.0f,0.0f };
		parent_transform.scale = { 1.0f,1.0f ,1.0f };
		parent_transform.rotation = { 0.0f,0.0f ,0.0f };

		auto parent = engine.GetComponentManager()->new_entity(true, name, KObjectType::parent);
		engine.GetComponentManager()->set_component<transform_component>(parent, parent_transform);
		int count = 0;

		for (auto& myMesh : model.getMeshes()) {
			render_component tmp_render_cmp;
			tmp_render_cmp.meshData = std::make_shared<Assimp_Mesh>(myMesh);

			transform_component tmp_transform_cmp;
			tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
			tmp_transform_cmp.scale = { 1.0f,1.0f ,1.0f };
			tmp_transform_cmp.rotation = { 0.0f,0.0f ,0.0f };
			tmp_transform_cmp.parent_id = parent;

			std::string child = name + " " + std::to_string(count);
			count++;

			auto entity = engine.GetComponentManager()->new_entity(true, child, KObjectType::child);
			//set material cmp  std::vector textu == mesh->textDiffuse

			if (myMesh.textures_.size() == 0) {
				material_cmp tmp_mat_cmp;
				Texture deffault("errorText.jpg", "../../assets/");
				deffault.type_ = TextureType::texture_diffuse;
				tmp_mat_cmp.textures_.push_back(deffault);
				engine.GetComponentManager()->set_component<material_cmp>(entity, tmp_mat_cmp);

			}
			else {

				material_cmp tmp_mat_cmp;
				tmp_mat_cmp.textures_ = myMesh.textures_;
				engine.GetComponentManager()->set_component<material_cmp>(entity, tmp_mat_cmp);
			}
			engine.GetComponentManager()->set_component<transform_component>(entity, tmp_transform_cmp);
			engine.GetComponentManager()->set_component<render_component>(entity, tmp_render_cmp);

		}
		id_ = parent;
	}
	else
	{
		for (auto& myMesh : model.getMeshes()) {
			transform_component tmp_transform_cmp;
			render_component tmp_render_cmp;
			tmp_render_cmp.meshData = std::make_shared<Assimp_Mesh>(myMesh);
			tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
			tmp_transform_cmp.scale = { 1.0f,1.0f ,1.0f };
			tmp_transform_cmp.rotation = { 0.0f,0.0f ,0.0f };
			tmp_transform_cmp.parent_id = 0;
			auto obj_entity = engine.GetComponentManager()->new_entity(true, name);


			if (myMesh.textures_.size() == 0) {
				material_cmp tmp_mat_cmp;
				Texture deffault("errorText.jpg", "../../assets/");
				deffault.type_ = TextureType::texture_diffuse;
				tmp_mat_cmp.textures_.push_back(deffault);
				engine.GetComponentManager()->set_component<material_cmp>(obj_entity, tmp_mat_cmp);

			}
			else {

				material_cmp tmp_mat_cmp;
				tmp_mat_cmp.textures_ = myMesh.textures_;
				engine.GetComponentManager()->set_component<material_cmp>(obj_entity, tmp_mat_cmp);
			}
			engine.GetComponentManager()->set_component<transform_component>(obj_entity, tmp_transform_cmp);
			engine.GetComponentManager()->set_component<render_component>(obj_entity, tmp_render_cmp);

			id_ = obj_entity;
		}
	}


}

size_t ObjSystem::GetObjId()
{
	return id_;
}

