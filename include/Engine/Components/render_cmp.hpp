#pragma once
#include <memory>
#include "./Renderer/assimp_mesh.hpp"


struct render_component
{
	std::shared_ptr<Assimp_Mesh> meshData;
	bool active = true;
	render_component() = default;
	render_component(render_component&& other) noexcept {
		std::swap(meshData, other.meshData);
	}
	render_component& operator=(render_component&& other) noexcept {
		if (this != &other)
		{
			meshData = other.meshData;
		}
		return *this;
	}
};


