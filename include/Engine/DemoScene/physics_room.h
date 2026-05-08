#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "Core/engine.hpp"
#include "Systems/phongsystem.h"
#include <Systems/Render/render_base.h>
#include <Systems/camera_sys.h>
#include <Systems/Audio/audio_buffer.hpp>
#include <Systems/Audio/audio_source.hpp>
#include <Systems/physic_sys.hpp>
#include "../Renderer/texture.hpp"
//#include "DemoScene/room_demo_scene.h"

class PhysicsRoom
{
public:

	PhysicsRoom();
	void InitRoom(Engine& engine, glm::vec3 parentPos);
	void StopMusic(Engine& engine);
	void Render(Engine& engine, size_t cameraId, bool& finalSceneActivated, RenderBase& render);
	void PlayMusic(Engine& engine);
	void Destroy(Engine& engine);
	void LauchBall(Engine& engine);
	void MakeWater(Engine& engine);
	~PhysicsRoom();
	std::map<std::string, size_t> objInRoom;
	size_t GetId();
	bool active = false;
	bool shoot = true;
private:
	std::vector<size_t> water_vector_;
	std::shared_ptr<PhysicSystem> physic_system_;
	size_t id_room;
	unsigned int music_;
	AudioBuffer buffer_;
	int n_cubes = 15;
	int n_spheres = 5;
	int n_busts = 6;
	std::shared_ptr<Texture> water_text_;
	std::shared_ptr<Texture> sphere_text_;
	std::shared_ptr<AudioSource> audio_source_;
	float counter = 0;
	float counter2 = 0;
	int n_created_balls=0;
	int n_created_cubes = 0;
};



