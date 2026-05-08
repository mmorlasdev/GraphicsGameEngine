#include "Systems/obj_threads.h"
#include "Core/basic_sources.hpp"
#include "Components/render_cmp.hpp"
#include "Components/transform_cmp.hpp"
#include <Managment/log.hpp>

//Crear funcion en engine que devuelva futuro a objsys

ObjThread::ObjThread(JobsSystem* js, Engine& engine)
{
	js_ = js;
	engine_ = &engine;
}

void ObjThread::makeObj(const std::string& path, const std::string& name)
{
	futureModels[name] = js_->add([path]() {return  Assimp_Model::make(path, false); });
}

void ObjThread::UpdateModel(Assimp_Model& myModel, const std::string& name) {

	if (myModel.getMeshCount() > 1)
	{
		transform_component parent_transform;
		parent_transform.position = { 0.0f, 0.0f,0.0f };
		parent_transform.scale = { 1.0f,1.0f ,1.0f };
		parent_transform.rotation = { 0.0f,0.0f ,0.0f };
		size_t parent = 0;

		parent = engine_->GetComponentManager()->new_entity(true, name, KObjectType::parent);


		engine_->GetComponentManager()->set_component<transform_component>(parent, parent_transform);
		int count = 0;

		for (auto& myMesh : myModel.getMeshes()) {
			render_component tmp_render_cmp;
			tmp_render_cmp.meshData = std::make_shared<Assimp_Mesh>(myMesh);

			transform_component tmp_transform_cmp;
			tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
			tmp_transform_cmp.scale = { 1.0f,1.0f ,1.0f };
			tmp_transform_cmp.rotation = { 0.0f,0.0f ,0.0f };
			tmp_transform_cmp.parent_id = parent;

			std::string child = name + " " + std::to_string(count);
			count++;

			auto entity = engine_->GetComponentManager()->new_entity(true, child, KObjectType::child);
			//childrens.push_back(entity);
			if (myMesh.textures_.size() == 0) {
				material_cmp tmp_mat_cmp;
				Texture deffault("errorText.jpg", "../../assets/");
				deffault.type_ = TextureType::texture_diffuse;
				tmp_mat_cmp.textures_.push_back(deffault);
				engine_->GetComponentManager()->set_component<material_cmp>(entity, tmp_mat_cmp);

			}
			else {

				material_cmp tmp_mat_cmp;
				tmp_mat_cmp.textures_ = myMesh.textures_;
				engine_->GetComponentManager()->set_component<material_cmp>(entity, tmp_mat_cmp);
			}
			engine_->GetComponentManager()->set_component<transform_component>(entity, tmp_transform_cmp);
			engine_->GetComponentManager()->set_component<render_component>(entity, tmp_render_cmp);

		}
		id_ = parent;


	}
	else
	{
		for (auto& myMesh : myModel.getMeshes()) {
			transform_component tmp_transform_cmp;
			render_component tmp_render_cmp;
			tmp_render_cmp.meshData = std::make_shared<Assimp_Mesh>(myMesh);
			tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
			tmp_transform_cmp.scale = { 1.0f,1.0f ,1.0f };
			tmp_transform_cmp.rotation = { 0.0f,0.0f ,0.0f };
			tmp_transform_cmp.parent_id = 0;
			auto obj_entity = engine_->GetComponentManager()->new_entity(true, name, KObjectType::parent);


			if (myMesh.textures_.size() == 0) {
				material_cmp tmp_mat_cmp;
				Texture deffault("errorText.jpg", "../../assets/");
				deffault.type_ = TextureType::texture_diffuse;
				tmp_mat_cmp.textures_.push_back(deffault);
				engine_->GetComponentManager()->set_component<material_cmp>(obj_entity, tmp_mat_cmp);

			}
			else {

				material_cmp tmp_mat_cmp;
				tmp_mat_cmp.textures_ = myMesh.textures_;
				engine_->GetComponentManager()->set_component<material_cmp>(obj_entity, tmp_mat_cmp);
			}
			engine_->GetComponentManager()->set_component<transform_component>(obj_entity, tmp_transform_cmp);
			engine_->GetComponentManager()->set_component<render_component>(obj_entity, tmp_render_cmp);

			id_ = obj_entity;
		}
	}
}

void ObjThread::checkFutures()
{
	if (futureModels.size() > 0) {
		for (auto& pair : futureModels) {
			if (pair.second.wait_for(std::chrono::seconds(0)) == std::future_status::ready) {
				auto myModel = pair.second.get();
				if (myModel) {

					//UpdateModel(mesh.value(), pair.first);

					if (myModel->getMeshCount() > 1)
					{
						transform_component parent_transform;
						parent_transform.position = { 0.0f, 0.0f,0.0f };
						parent_transform.scale = { 1.0f,1.0f ,1.0f };
						parent_transform.rotation = { 0.0f,0.0f ,0.0f };
						size_t parent = 0;

						parent = engine_->GetComponentManager()->new_entity(true, pair.first, KObjectType::parent);

						entitiesMap[pair.first] = parent;

						engine_->GetComponentManager()->set_component<transform_component>(parent, parent_transform);
						int count = 0;

						for (auto& myMesh : myModel->getMeshes()) {
							myMesh.setupMesh();
							render_component tmp_render_cmp;
							tmp_render_cmp.meshData = std::make_shared<Assimp_Mesh>(myMesh);

							transform_component tmp_transform_cmp;
							tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
							tmp_transform_cmp.scale = { 1.0f,1.0f ,1.0f };
							tmp_transform_cmp.rotation = { 0.0f,0.0f ,0.0f };
							tmp_transform_cmp.parent_id = parent;

							std::string child = pair.first  + std::to_string(count);
							count++;

							auto entity = engine_->GetComponentManager()->new_entity(true, child, KObjectType::child);
							//childrens.push_back(entity);
							if (myMesh.textures_.size() == 0) {
								material_cmp tmp_mat_cmp;
								Texture deffault("errorText.jpg", "../../assets/");
								deffault.type_ = TextureType::texture_diffuse;
								tmp_mat_cmp.textures_.push_back(deffault);
								engine_->GetComponentManager()->set_component<material_cmp>(entity, tmp_mat_cmp);

							}
							else {

								material_cmp tmp_mat_cmp;
								tmp_mat_cmp.textures_ = myMesh.textures_;
								engine_->GetComponentManager()->set_component<material_cmp>(entity, tmp_mat_cmp);
							}
							engine_->GetComponentManager()->set_component<transform_component>(entity, tmp_transform_cmp);
							engine_->GetComponentManager()->set_component<render_component>(entity, tmp_render_cmp);

						}
						id_ = parent;


					}
					else
					{
						for (auto& myMesh : myModel->getMeshes()) {

							myMesh.setupMesh();
							transform_component tmp_transform_cmp;
							render_component tmp_render_cmp;
							tmp_render_cmp.meshData = std::make_shared<Assimp_Mesh>(myMesh);
							tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
							tmp_transform_cmp.scale = { 1.0f,1.0f ,1.0f };
							tmp_transform_cmp.rotation = { 0.0f,0.0f ,0.0f };
							tmp_transform_cmp.parent_id = 0;
							auto obj_entity = engine_->GetComponentManager()->new_entity(true, pair.first, KObjectType::parent);
							entitiesMap[pair.first] = obj_entity;


							if (myMesh.textures_.size() == 0) {
								material_cmp tmp_mat_cmp;
								Texture deffault("errorText.jpg", "../../assets/");
								deffault.type_ = TextureType::texture_diffuse;
								tmp_mat_cmp.textures_.push_back(deffault);
								engine_->GetComponentManager()->set_component<material_cmp>(obj_entity, tmp_mat_cmp);

							}
							else {

								material_cmp tmp_mat_cmp;
								tmp_mat_cmp.textures_ = myMesh.textures_;
								engine_->GetComponentManager()->set_component<material_cmp>(obj_entity, tmp_mat_cmp);
							}
							engine_->GetComponentManager()->set_component<transform_component>(obj_entity, tmp_transform_cmp);
							engine_->GetComponentManager()->set_component<render_component>(obj_entity, tmp_render_cmp);

							id_ = obj_entity;
						}
					}

					KM_ERROR("Mesh is loaded in THREAD !")
				}
				futureModels.erase(pair.first);
			}
		}
	}
}

size_t ObjThread::GetObjId()
{
	return id_;
}

