#pragma once
#include <glm/glm.hpp>
#include <vector>

#include "Core/engine.hpp"

#include<glm/gtx/vector_angle.hpp>


class CameraSystem
{
public:

	CameraSystem(Engine* engine);
	~CameraSystem();
	size_t CreateCamera(glm::vec3 position = glm::vec3(0.0f),float FOVdeg = 45.0f,float NearPlane =0.01f,
					  float FarPlane = 1000.0f);

	void UpdateCamera();
	void UpdateCameraPosition();
	void CameraCanMove(size_t entity, bool can_move);
	void ChangeSensivity(float sensivity);
	void LookAt(size_t entity, glm::vec3 target);
private:
	Engine* engine_;
	float sensitivity_ = 100.0f;
	inline static bool camera_input_initialized = false;
	int camera_counter = 0;
};



