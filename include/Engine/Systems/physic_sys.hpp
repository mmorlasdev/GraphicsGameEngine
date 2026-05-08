#pragma once

#include "Components/transform_cmp.hpp"
#define PX_PHYSX_STATIC_LIB 1
#include <PxPhysicsAPI.h>
#include "Core/engine.hpp"
#include <Components/physics_cmp.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/ext/matrix_transform.hpp>

enum class GeometryType {

	kBox,
	kSphere,
	kCapsule,
	kPlane,
	kConvexMesh,
	kTriangleMesh,
	kHeightField,
};
struct MateriaPropertys{
	MateriaPropertys(float staticFriction, float dynamicFriction, float restitution) {
		staticFriction_ = staticFriction;
		dynamicFriction_ = dynamicFriction;
		restitution_ = restitution;
	}
	MateriaPropertys();
	float staticFriction_ = 0.5f ;
	float dynamicFriction_ = 0.5f;
	float restitution_ = 0.8f;
};

class PhysicSystem {

public:
	PhysicSystem(Engine &engine);
	void SleepEntity(size_t entity);
	void CreateNewBox(size_t entity = 0, glm::vec3 scale = glm::vec3(1.0f), ActorType type = ActorType::kStatic,
		MateriaPropertys m_prop = { 0.5f,0.5f, 0.5f }, float mass = 1.0f, glm::vec3 preTrf = glm::vec3(0.0f));
	void simulate();
	void CreateNewSphere(size_t entity = 0, glm::vec3 scale = glm::vec3(1.0f), ActorType type = ActorType::kStatic, MateriaPropertys m_prop = { 0.5f,0.5f, 0.5f }, float mass = 1.0f);
	void ChangeGravity(glm::vec3 gravity);
	void DisableGravity(size_t id = 0, bool enable = true);
	void SetLinearVelocity(size_t id, glm::vec3 velocity);
	void AddForce(size_t id, glm::vec3 velocity);
	void AddImpulse(size_t id, glm::vec3 velocity);
	void ChangeToKinematic(size_t id, bool isKinematic);
	physx::PxScene* GetScene() { return mScene; }
private:
	Engine *engine_;
	physx::PxDefaultAllocator	   mDefaultAllocatorCallback;
	physx::PxDefaultErrorCallback  mDefaultErrorCallback;
	physx::PxDefaultCpuDispatcher* mDispatcher = NULL;
	physx::PxTolerancesScale       mToleranceScale;
	physx::PxFoundation*		   mFoundation = NULL;
	physx::PxPhysics*			   mPhysics = NULL;
	physx::PxScene*				   mScene = NULL;
	physx::PxPvd*				   mPvd = NULL;

	void CreateNewPlane(physx::PxPlane plane = physx::PxPlane(0, 1, 0, 50),
		MateriaPropertys m_prop = { 0.5f,0.5f, 0.5f }, float density = 1.0f);
	glm::mat4 rotate_matrix(glm::vec3& rotation);

	
};

