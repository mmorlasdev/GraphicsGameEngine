#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "Core/engine.hpp"
#include "Systems/phongsystem.h"
#include <Systems/Render/render_base.h>
#include <Systems/camera_sys.h>
#include <Systems/Audio/audio_buffer.hpp>
#include <Systems/Audio/audio_source.hpp>
#include "room_music.h"

class RoomTV
{
public:

	RoomTV();
	void InitRoom(Engine& engine, CameraSystem& camera_system,glm::vec3 parentPos, PhongSystem phong);
	
	void Render(RenderBase& render, Engine& engine,size_t camera, RoomMusic& spotRoom);
	void PlayMusic(Engine& engine);
	void Destroy(Engine& engine);
	~RoomTV();
	std::map<std::string, size_t> objInRoom;
	size_t GetId();
	bool isActivated = false;
	std::vector<size_t> lightsInRoom;
	void StopMusic(Engine& engine);
private:
	void PlayScream(Engine& engine);


	std::shared_ptr<FrameBuffer> tv1_buffer;
	std::shared_ptr<FrameBuffer> tv2_buffer;
	std::shared_ptr<FrameBuffer> tv3_buffer;
	std::shared_ptr<FrameBuffer> tv4_buffer;
	size_t camera1;
	size_t camera2;
	size_t camera3;
	size_t camera4;
	size_t id_room;
	bool inPosition = false;
	bool playScream = true;
	float counter = 0;
	ALuint scream_buffer;
	ALuint music_bufer;
	AudioBuffer buffer;
	std::shared_ptr<AudioSource> audio_source_;

};



