#pragma once
#include <glm/glm.hpp>
#include <vector>
#include "Core/engine.hpp"
#include "Systems/phongsystem.h"
#include "Systems/obj_sys.h"
#include "DemoScene/room_TV.h"



class Room
{
public:

	Room();
	void InitSpotRoom(Engine& engine, PhongSystem& phong,glm::vec3 parentPos, glm::vec3 scaleParent, size_t cameraId, float speedCamera);
	void InitDirectionalRoom(Engine& engine, PhongSystem& phong, glm::vec3 parentPos, size_t cameraId, float speedCamera);
	void InitPointRoom(Engine& engine, PhongSystem& phong, glm::vec3 parentPos, glm::vec3 scaleParent);
	void InitFinalRoom(Engine& engine, PhongSystem& phong, glm::vec3 parentPos, glm::vec3 scaleParent);
	void RenderFinalRoom(Engine& engine, size_t cameraId, RenderBase& render);
	void RenderPointRoom(Engine& engine, size_t cameraId, RoomTV& tvRoom, size_t ambientEntity);
	void RenderDirectionalRoom(Engine& engine, size_t cameraId, Room& spotRoom);
	void RenderSpotRoom(Engine& engine, size_t cameraId, Room& pointRoom);
	void DeleteRoom(Engine& engine);
	void PlayMusic(Engine& engine);
	void StopMusic(Engine& engine);


	~Room();
	std::vector<size_t> objEntities;
	std::map<std::string, size_t> objInRoom;
	std::map<std::string, std::vector<size_t>> objSysInRoom;
	size_t GetId();
	bool isActivated;
private:
	size_t id_room;
	bool isNotInDoor;
	float counter;
	float counterInPoint;
	float saveVelocityCam;
	bool postProcessKernelActivated = true;
	unsigned int music_;
	AudioBuffer buffer_;
	std::shared_ptr<AudioSource> audio_source_;

};



