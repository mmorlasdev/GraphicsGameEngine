#pragma once
#include <vector>
#include <glm/glm.hpp>


#include "Components/transform_cmp.hpp"
#include "Core/engine.hpp"

class Attenuation {
public:
	static const glm::vec3 Att_7;
	static const glm::vec3 Att_13;
	static const glm::vec3 Att_20;
	static const glm::vec3 Att_32;
	static const glm::vec3 Att_50;
	static const glm::vec3 Att_65;
	static const glm::vec3 Att_100;
	static const glm::vec3 Att_160;
	static const glm::vec3 Att_200;
	static const glm::vec3 Att_325;
	static const glm::vec3 Att_600;
	static const glm::vec3 Att_1000;
	static const glm::vec3 Att_3250;


};
class PhongSystem
{

public:

	PhongSystem(Engine *engine);
	~PhongSystem();
	size_t  CreatePointLight(glm::vec3 position= glm::vec3(0.0f), glm::vec3 atenuation = glm::vec3( 0.7f,0.0014f,0.000007f ), glm::vec3 color = glm::vec3(1.0f),
						float specular_strength = 0.7);

	size_t  CreateSpotLight(glm::vec3 position = glm::vec3(0.0f), glm::vec3 atenuation = glm::vec3(0.7f, 0.0014f, 0.000007f), glm::vec3 direction = glm::vec3(0.0f), glm::vec3 color = glm::vec3(1.0f),
						float cut_off= 12.5f ,float outer_cut_off = 17.5f, float specular_strength = 0.7,bool shadows = true);

	size_t  CreateDirectionalLight(glm::vec3 direction = glm::vec3(0.0f,-1.0f,0.0f), glm::vec4 color = glm::vec4(1.0f), float specular_strength = 0.7);

	size_t  CreateAmbientLight(float ambient_strength = 0.1f, glm::vec4 color = glm::vec4(1.0f));


	
private:
	Engine *engine_;
	int num_point_lights = 0;
	int num_spot_lights = 0;
	int num_directional_light = 0;
	int num_ambient_light = 0;
	int n_lights = 0;
};

