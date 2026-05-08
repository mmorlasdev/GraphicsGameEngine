#include "Components/scene_object_cmp.hpp"
#include "Components/camera_cmp.hpp"
#include "Components/light_cmp.hpp"
#include "Components/transform_cmp.hpp"
#include "Systems/phongsystem.h"
#include "UI/UIExtension.h"


void UIExtension::Menu(Engine& engine) {
	static bool show_fps = false;
	static bool camera_options = false;

	if(ImGui::BeginMainMenuBar()){
	
		if (ImGui::BeginMenu("General"))
		{
			if (ImGui::BeginMenu("About"))
			{
				ImGui::Text("Engine developed by: Enrique Tarin & Marc Morlas");
				ImGui::EndMenu();
			}
			if (ImGui::BeginMenu("Motor Settings"))
			{
				ImGui::Checkbox("Show Details", &show_details);
				ImGui::Checkbox("Show Objects", &show_objects);

				ImGui::EndMenu();
			}
			if (ImGui::MenuItem("Show Fps"))
			{
				show_fps = !show_fps;
			}
			ImGui::EndMenu();
		}
		
		if (ImGui::BeginMenu("Camera"))
		{
			static int always_on = 0;
			static size_t selected_camera = 0;
			auto iterator_camera = engine.GetComponentManager()->get_iterator<camera_component>();

			for (auto it = iterator_camera.begin(); it != iterator_camera.last(); ++it) {
				
				if (it.isValid())
				{
					char buff[255];
					ImGui::SameLine();
					sprintf_s(buff, "Camera %llu ", (*it).id_);
					ImGui::RadioButton(buff, &always_on, static_cast<int>((*it).id_));
					if(always_on == (*it).id_)
					{
						(*it).isActivated_ = true;
						(*it).can_move = true;
						selected_camera = (*it).id_;
						engine.SetMainCamera(selected_camera);
					}else if(selected_camera !=0)
					{
						(*it).isActivated_ = false;
						(*it).can_move = false;

					}
				}
			}
			if(selected_camera !=0)
			{
				auto camera = engine.GetComponentManager()->get_component<camera_component>(selected_camera);
				auto tr = engine.GetComponentManager()->get_component<transform_component>(selected_camera);

				if (camera->isActivated_)
				{
					ImGui::NewLine();
					ImGui::DragFloat("speed ", &camera->speed, 0.001f, 0.0f, 1.0f);
					ImGui::InputFloat("FOVdeg", &camera->FOVdeg, 0.1f);
					ImGui::InputFloat("farPlane", &camera->farPlane, 0.1f);
					ImGui::InputFloat("nearPlane", &camera->nearPlane, 0.1f);
					ImGui::DragFloat3("Position", &tr->position.x, 1.0f, -10000.0f, 10000.0f);

				}
			}

			ImGui::EndMenu();
		}

		if (ImGui::BeginMenu("Lights"))
		{
			bool tmp = static_cast<bool>(engine.blinn);
			ImGui::Checkbox("Active blinn", &tmp);
			engine.blinn = tmp;
			ImGui::EndMenu();
		}
		if (show_fps)
		{
			ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
		}
		ImGui::EndMainMenuBar();
	}
	
	
}
void UIExtension::Objects(Engine& engine)
{
	static bool init = false;

	if(show_objects)
	{

		ImGui::Begin("Objects");
		if (!init)
		{
			ImGui::SetNextWindowSize({ 200,300 });
			init = true;
		}
		auto iterator = engine.GetComponentManager()->get_iterator<scene_object_cmp>();
		static int selected = 0;
		static bool view_child[100];
		int count = 0;
		for (auto it = iterator.begin(); it != iterator.last(); ++it) {
			if (it.isValid())
			{

				if ((*it).type == KObjectType::none) {
					ImGui::RadioButton((*it).name.c_str(), &selected, static_cast<int>((*it).id));
				}
				else if ((*it).type == KObjectType::parent) {
					ImGui::RadioButton((*it).name.c_str(), &selected, static_cast<int>((*it).id));
					std::string childs = (*it).name.c_str() + std::string(" childs");
					ImGui::Checkbox(childs.c_str(), &view_child[count]);
				}
				else if (view_child && (*it).type == KObjectType::child) {
					ImGui::RadioButton((*it).name.c_str(), &selected, static_cast<int>((*it).id));
				}
				count++;
			}
		}
		auto iterator_l = engine.GetComponentManager()->get_iterator<light_cmp>();

		for (auto it = iterator_l.begin(); it != iterator_l.last(); ++it) {
			if (it.isValid())
			{
				ImGui::RadioButton((*it).name.c_str(), &selected, static_cast<int>((*it).id));
			}
		}


		ImGui::End();
		if (show_details)
		{
			Details(engine, static_cast<size_t>(selected));		
		}
	}
	
}
void UIExtension::Details(Engine& engine,size_t id)
{
	static bool init = false;
	ImGui::Begin("Details");
	if (!init)
	{
		ImGui::SetNextWindowSize({ 200,300 });
		init = true;
	}
	if(id>0)
	{
		const auto transform = engine.GetComponentManager()->get_component<transform_component>(id);

		const auto scene = engine.GetComponentManager()->get_component<scene_object_cmp>(id);
		//ImGui::Checkbox("IsActivated", &scene->active);
		const auto camera = engine.GetComponentManager()->get_component<camera_component>(id);

		if (transform && !camera) {
			ImGui::Text("Transform");
			ImGui::DragFloat3("Position", &transform->position.x, 1.0f, -10000.0f, 10000.0f);
			ImGui::DragFloat3("Scale", &transform->scale.x, 1.0f, 0, 10000.0f);
			ImGui::DragFloat3("Rotation", &transform->rotation.x, 0.001f, -360.0f, 360.0f);
		}
		const auto light = engine.GetComponentManager()->get_component<light_cmp>(id);

		const std::vector<glm::vec3> attenuation_vector = { Attenuation::Att_7,Attenuation::Att_13,Attenuation::Att_20,Attenuation::Att_32,
											 Attenuation::Att_50,Attenuation::Att_65,Attenuation::Att_100,Attenuation::Att_160,
											 Attenuation::Att_200,Attenuation::Att_325,Attenuation::Att_600,Attenuation::Att_3250 };

		const char* attenuation[] = { "Distancia 7","Distancia 13","Distancia 20","Distancia 32","Distancia 50","Distancia 65","Distancia 100",
									"Distancia 160","Distancia 200","Distancia325","Distancia 600" , "Distancia 3250" };

		if(light)
		{
			ImGui::Text("Light");
			ImGui::ColorEdit3("color ", &light->color.x);
			ImGui::Checkbox("Active", &light->active);
			bool tmp = (bool)light->active_shadows;
			ImGui::Checkbox("shadows", &tmp);
			light->active_shadows = (int)tmp;
			
			ImGui::DragFloat("Near plane", &light->near_plane, 1.0f, 0.001f, 5000.0f);
			ImGui::DragFloat("far plane", &light->far_plane, 1.0f, 0.001f, 5000.0f);

			if (light->type == KLightType::AMBIENT)
			{
				ImGui::DragFloat("Ambient Strength", &light->specular_strength, 0.001f, 0.001f, 1.0f);
			}else
			{
				ImGui::DragFloat("Specular", &light->specular_strength, 0.001f, 0, 1.0f);
			}
			if (light->type == KLightType::POINT)
			{
				static bool point_att = false;

				char buff[255];

				sprintf_s(buff, "point light custom Attenuation ");

				ImGui::Checkbox(buff, &point_att);

				if (point_att)
				{
					ImGui::DragFloat3("Attenuation", &light->attenuation.x, 0.000001f, 0, 1.0f);
				}
				else
				{
					ImGui::Combo("Attenuation", &light->selected, attenuation, IM_ARRAYSIZE(attenuation));
					light->attenuation = attenuation_vector[light->selected];
				}

			}

			if (light->type == KLightType::SPOT)
			{

				ImGui::DragFloat3("Direcction", &light->direction.x, 1.0f, -1.0f, 1.0f);

				ImGui::DragFloat("Outer Cut Off", &light->outer_cut_off, 1.0f, -1.0f, 45.0f);

				if (light->outer_cut_off < light->cut_off) {
					light->cut_off = light->outer_cut_off;
				}

				ImGui::DragFloat("Cut Off", &light->cut_off, 1.0f, -1.0f, 45.0f);

				static bool spot_att = false;

				char buff[255];

				// ReSharper disable once CppDeprecatedEntity
				sprintf_s(buff, "Spot light custom attenuation ");

				ImGui::Checkbox(buff, &spot_att);
				if (spot_att)
				{
					ImGui::DragFloat3("Attenuation", &light->attenuation.x, 0.000007f, 0.000001f, 1.0f);

				}
				else
				{
					ImGui::Combo("Attenuation", &light->selected, attenuation, 12);
					light->attenuation = attenuation_vector[light->selected];
				}
			}
			if (light->type == KLightType::DIRECTIONAL)
			{
				ImGui::DragFloat3("Direction", &light->direction.x, 1.0f, -1.0f, 1.0f);
				ImGui::DragFloat("shadow directional distance_", &light->shadow_directional_distance_, 0.1f, 1.0f,0);
				ImGui::DragFloat("shadow_directional_ortho_distance", &light->shadow_directional_ortho_distance, 0.1f, 1.0f, 0);


			}
		}
		

		if (camera)
		{
			bool tmp = camera->isActivated_;
			ImGui::Checkbox("active camera", &tmp);
			camera->isActivated_ = (int)tmp;
			ImGui::Text("Camera");
			ImGui::DragFloat("speed ", &camera->speed, 0.001f, 0.0f, 1.0f);
			ImGui::InputFloat("FOVdeg", &camera->FOVdeg, 0.1f);
			ImGui::InputFloat("farPlane", &camera->farPlane, 0.1f);
			ImGui::InputFloat("nearPlane", &camera->nearPlane, 0.1f);
			ImGui::DragFloat3("Position", &transform->position.x, 1.0f, -10000.0f, 10000.0f);
			ImGui::DragFloat3("Rotation", &transform->rotation.x, 0.1f, -360.0f, 360.0f);
		}
	}
	else
	{
		ImGui::Text("No object selected");
	}
	ImGui::End();

}
void UIExtension::Scene(Engine& engine) {

	ImGui::Begin("Scene");
		static bool init = false;
		if (!init)
		{
			ImGui::SetWindowSize({ static_cast<float>(engine.GetMainWindow()->GetWith()),static_cast<float>(engine.GetMainWindow()->GetHeight())});
			ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
			init = true;
		}
		ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
		ImVec2 mSize = {viewportPanelSize.x, viewportPanelSize.y};
		if(engine.GetMainCamera()!=0)
		{
			auto camera = engine.GetComponentManager()->get_component<camera_component>(engine.GetMainCamera());
			camera->Wwidth = static_cast<int>( mSize.x);
			camera->Wheight = static_cast<int>(mSize.y);

			if(camera->Wwidth!=camera->LastWwidth && !(engine.GetGameCamera() == engine.GetMainCamera()))
			{
				camera->LastWwidth = static_cast<int>(mSize.x);
				camera->LastWheight = static_cast<int>(mSize.y);
				engine.getSceneBuffer()->Resize(static_cast<int32_t>(mSize.x), static_cast<int32_t>(mSize.y));
			}
		}
		// add rendered texture to ImGUI scene window
		uint64_t textureID = engine.getSceneBuffer()->GetTexture();

		ImGui::Image(reinterpret_cast<void*>(textureID), ImVec2{ mSize.x, mSize.y }, ImVec2{ 0, 1 }, ImVec2{ 1, 0 });

	ImGui::End();

}
void UIExtension::Game(Engine& engine){
	if(engine.GetGameCamera()!=0)
	{
		ImGui::Begin("Game");

		static bool init = false;
		if (!init)
		{
			ImGui::SetWindowSize({ static_cast<float>(engine.GetMainWindow()->GetWith()),static_cast<float>(engine.GetMainWindow()->GetHeight()) });
			ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
			init = true;
		}
		ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
		ImVec2 mSize = { viewportPanelSize.x, viewportPanelSize.y };
		auto camera = engine.GetComponentManager()->get_component<camera_component>(engine.GetGameCamera());
		camera->Wwidth = static_cast<int>(mSize.x);
		camera->Wheight = static_cast<int>(mSize.y);

		if (camera->Wwidth != camera->LastWwidth || camera->Wheight != camera->LastWheight)
		{
			camera->LastWwidth = static_cast<int>(mSize.x);
			camera->LastWheight = static_cast<int>(mSize.y);
			engine.getSceneBuffer()->Resize(static_cast<int32_t>(mSize.x), static_cast<int32_t>(mSize.y));

		}
		// add rendered texture to ImGUI scene window
		uint64_t textureID = engine.getGameBuffer()->GetTexture();
		ImGui::Image(reinterpret_cast<void*>(textureID), ImVec2{ mSize.x, mSize.y }, ImVec2{ 0, 1 }, ImVec2{ 1, 0 });
		ImGui::End();
	}
	

}
