#pragma once

#include <memory>
#include <glm/gtc/matrix_transform.hpp>
#include "Components/transform_cmp.hpp"
struct camera_component
{
	glm::mat4 view_;
	glm::mat4 projection_;
	bool isActivated_ ;
	glm::vec3 Orientation = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 LastOrientation = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);

	float FOVdeg;
	float nearPlane;
	float farPlane;
	bool can_move = true;
	int Wwidth;
	int Wheight;
	int LastWwidth;
	int LastWheight;
	size_t id_;
	bool firstClick_;
	float speed = 1.5f;
	camera_component() = default;

	camera_component(camera_component&& other) noexcept {
		std::swap(view_, other.view_);
		std::swap(projection_, other.projection_);
		std::swap(isActivated_, other.isActivated_);
		std::swap(id_, other.id_);
		std::swap(FOVdeg, other.FOVdeg);
		std::swap(nearPlane, other.nearPlane);
		std::swap(farPlane, other.farPlane);
		std::swap(Wwidth, other.Wwidth);
		std::swap(Wheight, other.Wheight);
		std::swap(firstClick_, other.firstClick_);
		std::swap(speed, other.speed);
		std::swap(can_move, other.can_move);
		std::swap(Up, other.Up);
		std::swap(Orientation, other.Orientation);
		std::swap(LastWwidth, other.LastWwidth);
		std::swap(LastWheight, other.LastWheight);
		std::swap(LastOrientation, other.LastOrientation);
	}

	camera_component& operator=( camera_component&& other) noexcept {
		if (this != &other)
		{
			view_ = other.view_;
			projection_ = other.projection_;
			isActivated_ = other.isActivated_;
			id_ = other.id_;
			
			FOVdeg = other.FOVdeg;
			nearPlane = other.nearPlane;
			farPlane = other.farPlane;
			Wwidth = other.Wwidth;
			Wheight = other.Wheight;
			speed = other.speed;
			can_move = other.can_move;
			LastWheight = other.LastWheight;
			LastWwidth = other.LastWwidth;
			LastOrientation = other.LastOrientation;

		}
		return *this;
	}

};


