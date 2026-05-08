#pragma once
#include <memory>
#include <glm/glm.hpp>
#include <glm/ext/matrix_transform.hpp>

struct transform_component
{
	glm::vec3 position = {0.0f,0.0f ,0.0f };
	glm::vec3 worldposition = { 0.0f,0.0f ,0.0f };

	glm::mat4 modelParent = glm::identity<glm::mat4>();
	glm::vec3 scale = {1.0f,1.0f,1.0f};
	glm::vec3 rotation = { 0.0f,0.0f ,0.0f };
	glm::vec4 rotationPhysics = { 0.0f,0.0f ,0.0f,0.0f };

	size_t parent_id = 0;
	bool usePhysics = false;
	transform_component() = default;
	transform_component(transform_component&& other) noexcept {
		std::swap(modelParent, other.modelParent);
		std::swap(position, other.position);
		std::swap(scale, other.scale);
		std::swap(rotation, other.rotation);
		std::swap(parent_id, other.parent_id);
		std::swap(worldposition, other.worldposition);

	}
	transform_component& operator=(transform_component&& other) noexcept {
		if (this != &other)
		{
			modelParent = other.modelParent;
			position = other.position;
			scale = other.scale;
			rotation = other.rotation;
			parent_id = other.parent_id;
			worldposition = other.worldposition;
		}
		return *this;
	}
};


