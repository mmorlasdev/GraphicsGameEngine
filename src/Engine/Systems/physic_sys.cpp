#include "Systems/physic_sys.hpp"

#include <Managment/log.hpp>
PhysicSystem::PhysicSystem(Engine &engine)
{
	engine_ = &engine;
	mFoundation = PxCreateFoundation(PX_PHYSICS_VERSION, mDefaultAllocatorCallback, mDefaultErrorCallback);
	if (!mFoundation) throw("PxCreateFoundation failed!");
	mPvd = PxCreatePvd(*mFoundation);
	physx::PxPvdTransport* transport = physx::PxDefaultPvdSocketTransportCreate("127.0.0.1", 5425, 10);
	mPvd->connect(*transport, physx::PxPvdInstrumentationFlag::eALL);
	mToleranceScale.length = 200;        // typical length of an object
	mToleranceScale.speed = 981 ;         // typical speed of an object, gravity*1s is a reasonable choice
	mPhysics = PxCreatePhysics(PX_PHYSICS_VERSION, *mFoundation, mToleranceScale, true, mPvd);
	physx::PxSceneDesc sceneDesc(mPhysics->getTolerancesScale());
	sceneDesc.gravity = physx::PxVec3(0.0f, -9.81f *10.0f, 0.0f);

	mDispatcher = physx::PxDefaultCpuDispatcherCreate(2);
	sceneDesc.cpuDispatcher = mDispatcher;
	sceneDesc.filterShader = physx::PxDefaultSimulationFilterShader;
	mScene = mPhysics->createScene(sceneDesc);
	mScene->setBounceThresholdVelocity(10.0f * 9.8f);
}

void PhysicSystem::SleepEntity(size_t entity)
{
	auto physics_entity = engine_->GetComponentManager()->get_component<physics_cmp>(entity);
	physx::PxRigidDynamic* dynamicActor = physics_entity->actor->is<physx::PxRigidDynamic>();
	dynamicActor->putToSleep();
}

void PhysicSystem::CreateNewPlane( physx::PxPlane plane,MateriaPropertys m_prop , float density)
{
	physx::PxMaterial* mMaterial = mPhysics->createMaterial(m_prop.staticFriction_, m_prop.dynamicFriction_, m_prop.restitution_);
	physx::PxRigidStatic* groundPlane = PxCreatePlane(*mPhysics, plane, *mMaterial);
	mScene->addActor(*groundPlane);
}
glm::mat4 PhysicSystem::rotate_matrix(glm::vec3& rotation)
{
	glm::mat4 rotate_matrix = glm::identity<glm::mat4>();
	rotate_matrix = glm::rotate(rotate_matrix, glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
	rotate_matrix = glm::rotate(rotate_matrix, glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
	rotate_matrix = glm::rotate(rotate_matrix, glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
	return rotate_matrix;
}
void PhysicSystem::DisableGravity(size_t id,bool enable)
{
	if (id != 0) {
		auto physics = engine_->GetComponentManager()->get_component<physics_cmp>(id);
		if (physics) {
			physics->actor->setActorFlag(physx::PxActorFlag::eDISABLE_GRAVITY, !enable);
		}
	}
	else {
		KM_ERROR(" Physics needed stay atached to an entity")
	}
}
void PhysicSystem::AddForce(size_t id, glm::vec3 velocity)
{
	if (id != 0) {
		auto physics = engine_->GetComponentManager()->get_component<physics_cmp>(id);

		if (physics) {
			physx::PxRigidDynamic* dynamicActor = physics->actor->is<physx::PxRigidDynamic>();
			if (dynamicActor) {
				dynamicActor->addForce({ velocity.x,velocity.y,velocity.z }, physx::PxForceMode::eFORCE, true);
			}
		}
	}
	else {
		KM_ERROR(" Physics needed stay atached to an entity")
	}
}
void PhysicSystem::AddImpulse(size_t id, glm::vec3 velocity)
{
	if (id != 0) {
		auto physics = engine_->GetComponentManager()->get_component<physics_cmp>(id);
		if (physics) {
			physx::PxRigidDynamic* dynamicActor = physics->actor->is<physx::PxRigidDynamic>();
			if (dynamicActor) {
				dynamicActor->addForce({ velocity.x,velocity.y,velocity.z }, physx::PxForceMode::eIMPULSE, true);
			}
		}
	}
	else {
		KM_ERROR(" Physics needed stay atached to an entity")
	}
}
void PhysicSystem::SetLinearVelocity(size_t id, glm::vec3 velocity)
{
	if (id != 0) {
		auto physics = engine_->GetComponentManager()->get_component<physics_cmp>(id);
		if (physics) {
			physx::PxRigidDynamic* dynamicActor = physics->actor->is<physx::PxRigidDynamic>();
			if (dynamicActor) {
				dynamicActor->setLinearVelocity({ velocity.x,velocity.y,velocity.z });
			}
		}
	}
	else {
		KM_ERROR(" Physics needed stay atached to an entity")
	}
}
void PhysicSystem::simulate()
{
	mScene->simulate(1.0f / 60.0f);
	mScene->fetchResults(true);
	auto iterator = engine_->GetComponentManager()->get_iterator<physics_cmp>();
	for (auto it = iterator.begin(); it != iterator.last(); ++it) {
		if (it.isValid())
		{
			auto transform = engine_->GetComponentManager()->get_component<transform_component>((*it).entity);
			if ((*it).type == ActorType::kDynamic) {

				if (transform->parent_id == 0) {
					physx::PxTransform pose = (*it).actor->getGlobalPose();
					transform->position = { pose.p.x,pose.p.y,pose.p.z };
					transform->worldposition = { pose.p.x,pose.p.y,pose.p.z };
					transform->rotationPhysics = { pose.q.x,pose.q.y,pose.q.z,pose.q.w };
				}
				if (transform) {
					physx::PxTransform pose = (*it).actor->getGlobalPose();
					transform->position = { pose.p.x,pose.p.y,pose.p.z };
					transform->worldposition = { pose.p.x,pose.p.y,pose.p.z };
					transform->rotation = { pose.q.x,pose.q.y,pose.q.z };
				}
				
				physx::PxRigidDynamic* dynamicActor = (*it).actor->is<physx::PxRigidDynamic>();
				if (dynamicActor && !(*it).beSleep) {
					dynamicActor->wakeUp();
				
				}
			}
			else {
				
				auto quat = glm::toQuat(rotate_matrix(transform->rotation));
				physx::PxQuat pxquat(quat.x, quat.y, quat.z, quat.w);
				auto pxtransform = physx::PxTransform(transform->worldposition.x, transform->worldposition.y,
													  transform->worldposition.z, pxquat);
				(*it).actor->setGlobalPose(pxtransform);

			}
		}
	}
}
void PhysicSystem::ChangeToKinematic(size_t id, bool isKinematic) {

	engine_->GetComponentManager()->get_component<physics_cmp>(id)->actor->is<physx::PxRigidDynamic>()->setRigidBodyFlag(physx::PxRigidBodyFlag::eKINEMATIC, false);
}
void PhysicSystem::CreateNewSphere(size_t entity, glm::vec3 scale ,ActorType type, MateriaPropertys m_prop, float mass)
{
	if (entity != 0) {
		physics_cmp physics_component;
		physics_component.mMaterial = mPhysics->createMaterial(m_prop.staticFriction_, m_prop.dynamicFriction_, m_prop.restitution_);
		physics_component.actor = nullptr;
		physics_component.entity = entity;
		physics_component.type = type;
		glm::vec3 position = { 0.0f,0.0f,0.0f };
		auto transform = engine_->GetComponentManager()->get_component<transform_component>(entity);
		std::shared_ptr<physx::PxGeometry> geometry = std::make_shared<physx::PxSphereGeometry>(physx::PxSphereGeometry(transform->scale.x));
		physx::PxShape* shape = mPhysics->createShape(*geometry, *physics_component.mMaterial);
		
		if (transform->parent_id != 0) {

			auto parent = engine_->GetComponentManager()->get_component<transform_component>(transform->parent_id);
			position = parent->position;

		}
		position += transform->position;

		auto quad = glm::toQuat(rotate_matrix(transform->rotation));

		physx::PxQuat pxquat(quad.x, quad.y, quad.z, quad.w);
		auto pxtransform = physx::PxTransform(position.x, position.y, position.z, pxquat);
		switch (type) {

			case ActorType::kStatic: {

				physx::PxRigidStatic* box = mPhysics->createRigidStatic(pxtransform);
			
				box->attachShape(*shape);
				physics_component.actor = box;

				break;
			}

			case ActorType::kDynamic: {
				transform->usePhysics = true;
				physx::PxRigidDynamic* box = mPhysics->createRigidDynamic(pxtransform);
			
				box->attachShape(*shape);
			
				physx::PxRigidBodyExt::updateMassAndInertia(*box, mass);
				physics_component.actor = box;
				break;
			}

			default:
				break;
		}


		if (physics_component.actor) {
			mScene->addActor(*physics_component.actor);
		}

		engine_->GetComponentManager()->set_component<physics_cmp>(entity, physics_component);
		shape->release();
		geometry.reset();
	}
}
void PhysicSystem::ChangeGravity(glm::vec3 gravity)
{
	mScene->setGravity({ gravity.x,gravity.y,gravity.z });

}

void PhysicSystem::CreateNewBox(size_t entity,glm::vec3 scale,ActorType type,  MateriaPropertys m_prop, float mass, glm::vec3 preTrf)
{
	if (entity != 0) {
		physics_cmp physics_component;
		physics_component.mMaterial = mPhysics->createMaterial(m_prop.staticFriction_, m_prop.dynamicFriction_, m_prop.restitution_);
		physics_component.actor = nullptr;
		physics_component.entity = entity;
		physics_component.type = type;
		glm::vec3 position = { 0.0f,0.0f,0.0f };
		auto transform = engine_->GetComponentManager()->get_component<transform_component>(entity);
		 
		std::shared_ptr<physx::PxGeometry> geometry = std::make_shared<physx::PxBoxGeometry>(physx::PxBoxGeometry(scale.x,
				scale.y, scale.z));
		physx::PxShape* shape = mPhysics->createShape(*geometry, *physics_component.mMaterial );
		shape->setLocalPose({ preTrf.x,preTrf .y,preTrf.z});

		if (transform->parent_id !=0) {

			auto parent = engine_->GetComponentManager()->get_component<transform_component>(transform->parent_id);
			position = parent->position;
			
		}
		position += transform->position;


		switch (type) {

			case ActorType::kStatic: {
				auto quad = glm::toQuat(rotate_matrix(transform->rotation));
				physx::PxQuat pxquat(quad.x, quad.y, quad.z, quad.w);
				auto pxtransform = physx::PxTransform(position.x, position.y, position.z, pxquat);
				physx::PxRigidStatic* box = mPhysics->createRigidStatic(pxtransform);
				box->attachShape(*shape);
				physics_component.actor = box;
				
				break;
			}
			 
			case ActorType::kDynamic: {
				transform->usePhysics = true;
				auto quat = glm::toQuat(rotate_matrix(transform->rotation));
				physx::PxQuat pxquat(quat.x, quat.y, quat.z, quat.w);
				auto pxtransform = physx::PxTransform(position.x, position.y, position.z, pxquat);
				physx::PxRigidDynamic* box = mPhysics->createRigidDynamic(pxtransform);
				box->attachShape(*shape);

				//box->setMass(mass);
				physx::PxRigidBodyExt::updateMassAndInertia(*box, mass);
				physics_component.actor = box;
				break;
			}

			default:
				break;
		}
		

		if (physics_component.actor) {
			mScene->addActor(*physics_component.actor);
		}
		engine_->GetComponentManager()->set_component<physics_cmp>(entity, physics_component);
		shape->release();
		geometry.~shared_ptr();

	}
	else {
		KM_ERROR(" Physics needed stay atached to an entity")
	}
}
