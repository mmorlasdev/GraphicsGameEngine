#pragma once
#include <memory>
#include <string>
#include <glm/glm.hpp>

enum class KLightType
{
	AMBIENT=0,
	DIRECTIONAL= 1,
	POINT = 2,
	SPOT = 3
};
struct light_cmp
{
    glm::vec3 attenuation;
    glm::vec3 color;
	glm::vec3 direction;
	float ambient_strength;
	float far_plane;
	float near_plane;
	float shadow_directional_distance_ = 50.0f;
	float shadow_directional_ortho_distance = 500.0f;
	float shadow_angle_ortho_distance = 500.0f;

	bool active;
	int active_shadows = 1;
	size_t id;
	float specular_strength;
	float cut_off;
	float outer_cut_off;
	KLightType type;
	std::string name;
	glm::mat4 light_space_matrix;
	glm::vec3 position;

	// IMGUI

	int selected = 0;

	light_cmp() = default;
	light_cmp(light_cmp&& other) noexcept
    {
	    std::swap(attenuation, other.attenuation);
	    std::swap(color, other.color);
	    std::swap(id, other.id);
	    std::swap(specular_strength, other.specular_strength);
	    std::swap(selected, other.selected);
	    std::swap(type, other.type);
	    std::swap(direction, other.direction);
	    std::swap(ambient_strength, other.ambient_strength);
		std::swap(active, other.active);
		std::swap(cut_off, other.cut_off);
		std::swap(outer_cut_off, other.outer_cut_off);
		std::swap(name, other.name);
		std::swap(active_shadows, other.active_shadows);
		std::swap(light_space_matrix, other.light_space_matrix);
		std::swap(position, other.position);
		std::swap(near_plane, other.near_plane);
		std::swap(far_plane, other.far_plane);


		
    }

    light_cmp& operator=(light_cmp&& other) noexcept {
		if (this != &other)
		{
			attenuation = other.attenuation;
			color = other.color;
			direction = other.direction;
			ambient_strength = other.ambient_strength;
			active = other.active;
			id = other.id;
			specular_strength = other.specular_strength;
			cut_off = other.cut_off;
			outer_cut_off = other.outer_cut_off;
			type = other.type;
			selected = other.selected;
			active_shadows = other.active_shadows;
			light_space_matrix = other.light_space_matrix;
			position = other.position;
			near_plane = other.near_plane;
			far_plane = other.far_plane;

		}
		return *this;
	}
};


