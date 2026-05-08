#include "Systems/phongsystem.h"
#include <Components/scene_object_cmp.hpp>

#include "Components/light_cmp.hpp"
#include <Components/render_cmp.hpp>
#include <Core/basic_sources.hpp>

const glm::vec3 Attenuation::Att_7 = { 1.0f, 0.7f, 1.8f };
const glm::vec3 Attenuation::Att_13 = { 1.0f,0.22f,0.44f };
const glm::vec3 Attenuation::Att_20 = { 1.0f,0.35f,0.20f };
const glm::vec3 Attenuation::Att_32 = { 1.0f,0.14f,0.07f };
const glm::vec3 Attenuation::Att_50 = { 1.0f,0.09f,0.032f };
const glm::vec3 Attenuation::Att_65 = { 1.0f,0.07f,0.017f };
const glm::vec3 Attenuation::Att_100 = { 1.0f,0.045f,0.0075f };
const glm::vec3 Attenuation::Att_160 = { 1.0f,0.027f,0.0028f };
const glm::vec3 Attenuation::Att_200 = { 1.0f,0.022f,0.0019f };
const glm::vec3 Attenuation::Att_325 = { 1.0f,0.014f,0.0007f };
const glm::vec3 Attenuation::Att_600 = { 1.0f,0.007f,0.0002f };
const glm::vec3 Attenuation::Att_1000 = { 1.0f,0.003f,0.000002f };
const glm::vec3 Attenuation::Att_3250 = { 1.0f,0.0014f,0.000007f };

PhongSystem::PhongSystem(Engine* engine) {
	engine_ = engine;

}

PhongSystem::~PhongSystem()
{

}

size_t PhongSystem::CreatePointLight(glm::vec3 position, glm::vec3 attenuation, glm::vec3 color, float specular_strength) {

    light_cmp tmp_point_light;
    transform_component tmp_transform_cmp;
	tmp_transform_cmp.position = position;
    auto entity = engine_->GetComponentManager()->new_entity();
    char buf[32];
    sprintf_s(buf, "Point Light %d", num_point_lights);
    tmp_point_light.name = buf; 
    tmp_point_light.attenuation = attenuation;
    tmp_point_light.color = color;
    tmp_point_light.direction = glm::vec3(0.0f);
    tmp_point_light.ambient_strength = 0.0f;
    tmp_point_light.active = true;
    tmp_point_light.id = entity;
    tmp_point_light.specular_strength = specular_strength;
    tmp_point_light.cut_off = 0.0f;
    tmp_point_light.outer_cut_off = 0.0f;
    tmp_point_light.type = KLightType::POINT;
    tmp_point_light.near_plane = 1.0f;
    tmp_point_light.far_plane = 2500.0f;
    num_point_lights++;
    engine_->GetComponentManager()->set_component<transform_component>(entity, tmp_transform_cmp);

    engine_->GetComponentManager()->set_component<light_cmp>(entity, tmp_point_light);
    return entity;

}

size_t PhongSystem::CreateSpotLight(glm::vec3 position,  glm::vec3 attenuation, glm::vec3 direction, glm::vec3 color, float cut_off, float outer_cut_off, float specular_strength,bool shadows)
{
    light_cmp tmp_spot_light;
    transform_component tmp_transform_cmp;

    auto entity = engine_->GetComponentManager()->new_entity();
    tmp_spot_light.id = entity;

    char buf[32];
    sprintf_s(buf, "Spot Light %d", num_spot_lights);
    tmp_spot_light.name = buf;
    tmp_spot_light.attenuation = attenuation;
    tmp_spot_light.color = color;
    tmp_spot_light.direction = direction;
    tmp_spot_light.active = true;
    tmp_spot_light.id = entity;
    tmp_spot_light.specular_strength = specular_strength;
    tmp_spot_light.cut_off = cut_off;
    tmp_spot_light.active_shadows = shadows;
    tmp_spot_light.outer_cut_off = outer_cut_off;
    tmp_spot_light.type = KLightType::SPOT;
    tmp_spot_light.far_plane = 1000.0f;
    tmp_spot_light.near_plane = 10.0f,
	tmp_transform_cmp.position = position;

    num_spot_lights++;
    n_lights++;
    engine_->GetComponentManager()->set_component<light_cmp>(entity, tmp_spot_light);
    engine_->GetComponentManager()->set_component<transform_component>(entity, tmp_transform_cmp);
    return entity;

}

size_t PhongSystem::CreateDirectionalLight(glm::vec3 direction, glm::vec4 color, float specular_strength )
{
    light_cmp tmp_directional_light;

    auto entity = engine_->GetComponentManager()->new_entity();

    char buf[32];
    sprintf_s(buf, "Directional Light %d", num_directional_light);
    tmp_directional_light.name = buf;
    tmp_directional_light.attenuation = glm::vec3(0.0f);
    tmp_directional_light.color = color;
    tmp_directional_light.direction = direction;
    tmp_directional_light.ambient_strength = 0.0f;
    tmp_directional_light.near_plane = 0.01f;
    tmp_directional_light.far_plane = 500.0f;
    if(num_directional_light>0)
    {
	    tmp_directional_light.active = false;
    }
    else
    {
        tmp_directional_light.active = true;

    }
    tmp_directional_light.id = entity;
    tmp_directional_light.specular_strength = specular_strength;
    tmp_directional_light.cut_off = 0.0f;
    tmp_directional_light.outer_cut_off = 0.0f;
    tmp_directional_light.type = KLightType::DIRECTIONAL;
    tmp_directional_light.active_shadows = true;


    num_directional_light++;
    n_lights++;
    engine_->GetComponentManager()->set_component<light_cmp>(entity, tmp_directional_light);
    return entity;


}

size_t PhongSystem::CreateAmbientLight(float ambient_strength, glm::vec4 color)
{
    light_cmp tmp_ambient_light;

    auto entity = engine_->GetComponentManager()->new_entity();

    char buf[32];
    sprintf_s(buf, "Ambient Light %d", num_ambient_light);
    tmp_ambient_light.name = buf;

    tmp_ambient_light.attenuation = glm::vec3(0.0f);
    tmp_ambient_light.color = color;
    tmp_ambient_light.direction = glm::vec3(0.0f);;
    tmp_ambient_light.specular_strength = ambient_strength;
    if (num_ambient_light > 0)
    {
        tmp_ambient_light.active = false;
    }
    else
    {
        tmp_ambient_light.active = true;

    }
    tmp_ambient_light.id = entity;

    tmp_ambient_light.cut_off = 0.0f;
    tmp_ambient_light.outer_cut_off = 0.0f;
    tmp_ambient_light.type = KLightType::AMBIENT;

    num_ambient_light++;
    n_lights++;

    engine_->GetComponentManager()->set_component<light_cmp>(entity, tmp_ambient_light);
    return entity;
}

