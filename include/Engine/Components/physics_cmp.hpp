#pragma once
#include <glm/glm.hpp>
#include <PxPhysicsAPI.h>

enum class ActorType {

	kStatic,
	kDynamic,
};

struct physics_cmp {
	physx::PxRigidActor* actor = nullptr;
	physx::PxMaterial* mMaterial = nullptr;
	size_t entity = 0;
	ActorType type = ActorType::kStatic;
	bool beSleep = true;
	physics_cmp(physics_cmp&& other) noexcept {
		std::swap(actor, other.actor);
		std::swap(mMaterial, other.mMaterial);
		std::swap(entity, other.entity);
		std::swap(type, other.type);
	}
	physics_cmp() = default;

	physics_cmp& operator=(physics_cmp&& other) noexcept {
		if (this != &other)
		{
			actor = other.actor;
			mMaterial = other.mMaterial;
			entity = other.entity;	
			type = other.type;	
		}
		return *this;
	}
};




