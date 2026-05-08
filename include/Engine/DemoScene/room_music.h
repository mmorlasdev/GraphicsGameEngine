#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "Core/engine.hpp"
#include "Systems/phongsystem.h"
#include <Systems/Render/render_base.h>
#include <Systems/camera_sys.h>
#include <Systems/Audio/audio_buffer.hpp>
#include <Systems/Audio/audio_source.hpp>
#include "physics_room.h"

class RoomMusic
{
public:

	RoomMusic();
	void InitRoom(Engine& engine, glm::vec3 parentPos, PhongSystem phong);
	
	void Render( Engine& engine, size_t cameraId, PhysicsRoom& physicsRoom, size_t ambientId);
	void PlayMusic(Engine& engine);
	void StopMusic(Engine& engine);
	void Destroy(Engine& engine);
	~RoomMusic();
	std::map<std::string, size_t> objInRoom;
	size_t GetId();
	bool isActivated = false;
	std::vector<size_t> lightsInRoom;

private:
	size_t id_room;
	bool inPosition = false;
	float counter = 0;
	unsigned int music_;
	AudioBuffer buffer_;
	size_t id_source_1 = 0;
	int n_cubes = 200;
	bool isNotInDoor;
	std::shared_ptr<AudioSource> audio_source_;
};



