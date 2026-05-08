#include "DemoScene/physics_room.h"
#include "Components/transform_cmp.hpp"
#include "Systems/obj_sys.h"
#include <Components/light_cmp.hpp>
#include <Components/audio_cmp.hpp>




PhysicsRoom::PhysicsRoom()
{

}

void PhysicsRoom::InitRoom(Engine& engine, glm::vec3 parentPos) {

    physic_system_ = std::make_shared<PhysicSystem >(engine);
    /* --------------------------- HABITACIÓN --------------------------- */
    Texture concreteText("pockedconcrete1-albedo.png", "../../assets/Texture");
    concreteText.type_ = TextureType::texture_diffuse;

    transform_component room_transform;
    room_transform.position = parentPos;
    room_transform.scale = { 1.0f,1.0f ,1.0f };
    room_transform.rotation = { 0.0f,0.0f ,0.0f };

    auto room = engine.GetComponentManager()->new_entity(true, "Physics Room", KObjectType::parent);
    engine.GetComponentManager()->set_component<transform_component>(room, room_transform);
    id_room = room;
    /*----------------------- FLOOR -------------------------*/

    std::string cubeString = "../../assets/test_uvcube.fbx";
    ObjSystem floor(cubeString, engine, "floor", room, KObjectType::child);
    transform_component* tmpTransformPlatform = engine.GetComponentManager()->get_component<transform_component>(floor.GetObjId());
    tmpTransformPlatform->scale = { 5.50f ,0.1f ,1.0f };
    tmpTransformPlatform->position = { 0.0f,-200.0f,-1100.0f };
	tmpTransformPlatform->rotation = { 0.0f,90.00f,0.0f };
    objInRoom["floor"] = floor.GetObjId();

    physic_system_->CreateNewBox(floor.GetObjId(), { tmpTransformPlatform->scale.x * 200,tmpTransformPlatform->scale.y * 200,
                                                    tmpTransformPlatform->scale.z * 200 }, ActorType::kStatic, {0.9f,0.9f,0.9f});

    auto floor_material = engine.GetComponentManager()->get_component<material_cmp>(floor.GetObjId())->textures_[0] = concreteText;

    /*----------------------- ROOF -------------------------*/

    ObjSystem roof(cubeString, engine, "roof", room, KObjectType::child);
    transform_component* roof_Transform = engine.GetComponentManager()->get_component<transform_component>(roof.GetObjId());
    roof_Transform->scale = { 5.5f ,0.1f ,1.0f };
    roof_Transform->position = { 0.0f,220.0f,-1100.0f };
	roof_Transform->rotation = { 0.0f,90.0f,0.0f };
    objInRoom["roof"] = roof.GetObjId();

    physic_system_->CreateNewBox(roof.GetObjId(), { roof_Transform->scale.x * 200,roof_Transform->scale.y * 200,
                                                roof_Transform->scale.z * 200 }, ActorType::kStatic);
    Texture roof_text("patchy_cement1_Base_Color.png", "../../assets/Texture");
    roof_text.type_ = TextureType::texture_diffuse;
    engine.GetComponentManager()->get_component<material_cmp>(roof.GetObjId())->textures_[0] = roof_text;

    /*----------------------- LEFT WALL -------------------------*/

    ObjSystem leftWall(cubeString, engine, "leftWall", room, KObjectType::child);
    transform_component* left_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(leftWall.GetObjId());
    left_wall_transform_component->scale = { 5.5f ,0.1f ,1.0f };
    left_wall_transform_component->position = { -220.0f,18.0f,-1100.0f };
    left_wall_transform_component->rotation = { 270.000f,0.0f,-90.0f };
    auto leftWall_material = engine.GetComponentManager()->get_component<material_cmp>(leftWall.GetObjId());
    objInRoom["leftWall"] = leftWall.GetObjId();
    physic_system_->CreateNewBox(leftWall.GetObjId(), { left_wall_transform_component->scale.x * 200,left_wall_transform_component->scale.y * 200,
                                            left_wall_transform_component->scale.z * 200 }, ActorType::kStatic);

    Texture Wall("patio_tiles_diff_4k.jpg", "../../assets/Texture");
    Wall.type_ = TextureType::texture_diffuse;

 engine.GetComponentManager()->get_component<material_cmp>(leftWall.GetObjId())->textures_[0] = Wall;

    /*----------------------- RIGHT WALL -------------------------*/
    ObjSystem rightWall(cubeString, engine, "righttWall", room, KObjectType::child);
    transform_component* right_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(rightWall.GetObjId());
    right_wall_transform_component->scale = { 5.5f ,1.0f ,0.100f };
    right_wall_transform_component->position = { 220.0f,18.0f,-1100.0f };
    right_wall_transform_component->rotation = { -90.0f,-90.0f,-90.0f };
    objInRoom["rightWall"] = rightWall.GetObjId();
    physic_system_->CreateNewBox(rightWall.GetObjId(), { right_wall_transform_component->scale.x * 200,right_wall_transform_component->scale.y * 200,
                                          right_wall_transform_component->scale.z * 200 }, ActorType::kStatic);

    engine.GetComponentManager()->get_component<material_cmp>(rightWall.GetObjId())->textures_[0] = Wall;

    /*  -----------------------LADRILLOS --------------------------------*/
    Texture cubetext("brick-wall_albedo.png", "../../assets/Texture");
    cubetext.type_ = TextureType::texture_diffuse;
    for (int i = 0; i < n_cubes; i++) {
        for (int j = 0; j < n_cubes ; j++) {
			ObjSystem cube(cubeString, engine, "cube" + std::to_string(n_created_cubes));
			transform_component* tmpTransformPlatform = engine.GetComponentManager()->get_component<transform_component>(cube.GetObjId());
			tmpTransformPlatform->scale = { 0.05f ,0.05f ,0.05f };
			tmpTransformPlatform->position = { 125 - 21.0f*j,-169.527f+i*20.0f ,-7750.0f };
			tmpTransformPlatform->usePhysics = false;
			objInRoom["cube" + std::to_string(n_created_cubes)] = cube.GetObjId();
			physic_system_->CreateNewBox(cube.GetObjId(), { tmpTransformPlatform->scale.x * 200,tmpTransformPlatform->scale.y * 200,
																	tmpTransformPlatform->scale.z * 200 }, ActorType::kDynamic, { 0.1f,0.1f,1.0f }, 0.25f);
            physic_system_->SleepEntity(cube.GetObjId());
            engine.GetComponentManager()->get_component<material_cmp>(cube.GetObjId())->textures_[0] = cubetext;
			physic_system_->ChangeToKinematic(cube.GetObjId(), true);
			n_created_cubes++;
        }
    }
  
    /*-------------------------- FUENTE -------------------------- */

    ObjSystem Fountain("../../assets/Fountain_08_fbx/Fountain.fbx", engine, "Fountain", room, KObjectType::child);
    transform_component* fountain_trf = engine.GetComponentManager()->get_component<transform_component>(Fountain.GetObjId());
    fountain_trf->scale = { 0.080f ,0.080f ,0.080f };
    fountain_trf->position = { 0.0f,-178.000f,-1100.0f };
    fountain_trf->rotation = { 0.0f,0.0f,0.0f };
    objInRoom["Fountain"] = Fountain.GetObjId();
	int i = 0;
    for (auto fountain : Fountain.GetChildrens()) {
        std::string name = "Fountain" + std::to_string(i);
        objInRoom[name] = fountain;
        i++;
    }
    Texture FountainText("marble.png", "../../assets/directionalLightScene");
    FountainText.type_ = TextureType::texture_diffuse;
    engine.GetComponentManager()->get_component<material_cmp>(Fountain.GetChildrens()[0])->textures_[0] = FountainText;

    water_text_ = std::make_shared<Texture>("water.jpg", "../../assets/Texture");
    water_text_->type_ = TextureType::texture_diffuse;

    engine.GetComponentManager()->get_component<material_cmp>(Fountain.GetChildrens()[1])->textures_[0] = *water_text_;

	/*-------------------------- INPUT -------------------------- */
   engine.GetMainWindow()->input.AddAction("Saltar", PhisicalInput::Space);


   /*-------------------------- ESFERAS -------------------------- */

   sphere_text_ = std::make_shared<Texture>("layered-rock1-albedo.png", "../../assets/Texture");
   sphere_text_->type_ = TextureType::texture_diffuse;

   /*-------------------------- BUSTOS -------------------------- */
   for (int i = 0; i < n_busts; i++) {
       ObjSystem Bust("../../assets/Busto/12328_Statue_v1_L2.obj", engine, "Busto" + std::to_string(i), room, KObjectType::child);
       transform_component* bust_trf = engine.GetComponentManager()->get_component<transform_component>(Bust.GetObjId());
       objInRoom["Busto" + std::to_string(i)] = Bust.GetObjId();
       if (i % 2) {
           bust_trf->scale = { 1.0f ,1.0f,1.0f };
           bust_trf->position = { 165.0f ,-180.0f,-300.0f * (i + 1) };
           bust_trf->rotation = { -90.00f,0.0f,-90.00f };
       }
       else {
           bust_trf->scale = { 1.0f ,1.0f,1.0f };
           bust_trf->position = { -176.0f ,-180.0f,-300.0f * (i + 1) };
           bust_trf->rotation = { -90.00f,0.0f,90.00f };
       }
       physic_system_->CreateNewBox(Bust.GetObjId(), { 20.0f,20,50.0f }, ActorType::kStatic, { 0.9f,0.1f,0.1f }, 1.0f, { 0.0f,0.0f,50.0f });

  }

   // -------------------------- MUSICA --------------------------
   music_ = buffer_.AddAudio("../../assets/Audio/ru-frequence-drowsy-195072.ogg");
   std::srand(static_cast<unsigned int>(std::time(0)));
}

void PhysicsRoom::StopMusic(Engine& engine)
{
	audio_source_->Stop();
	engine.GetComponentManager()->clearAll(objInRoom["Music1"]);
	objInRoom.erase("Music1");
	audio_source_.reset();
	buffer_.getAudioBuffer().clear();
	buffer_.getAudioBuffer().shrink_to_fit();

}

void PhysicsRoom::PlayMusic(Engine &engine) {

	audio_source_ = std::make_shared<AudioSource>(&engine);
	objInRoom["Music1"] = audio_source_->getEntity();
    audio_source_->PlayAudio2D(music_);
    audio_source_->setLoopSound(true);
}

void PhysicsRoom::Destroy(Engine& engine)
{

    if (!water_vector_.empty()) {
        int i = 0;
        for (auto entity : water_vector_) {
            if (entity != 0) {
                auto actor = engine.GetComponentManager()->get_component<physics_cmp>(entity);
                if (actor) {
                    physic_system_->GetScene()->removeActor(*actor->actor);
                    actor->actor->release();
                    engine.GetComponentManager()->clearAll(entity);
                    water_vector_[i] = 0;
                    i++;
                }
            }

        }
        water_vector_.clear();
    }
    for (auto entity : objInRoom) {
		engine.GetComponentManager()->clearAll(entity.second); 
    }
	
	objInRoom.clear();
	buffer_.getAudioBuffer().clear();
}
void PhysicsRoom::LauchBall(Engine& engine)
{
    for (int i = 0; i < n_created_cubes; i++) {
        physic_system_->ChangeToKinematic(objInRoom["cube" + std::to_string(i)], false);
    }
    ObjSystem LaunchSphere("../../assets/sphere.obj", engine, "LaunchSphere" + std::to_string(n_created_balls), id_room, KObjectType::child);
    auto ball = LaunchSphere.GetObjId();
    transform_component* transform_sphere2 = engine.GetComponentManager()->get_component<transform_component>(ball);
    transform_sphere2->scale = { 30.0f ,30.0f,30.0f };
    transform_sphere2->position = { 0.0f,0.0f,-300.0f };
    transform_sphere2->rotation = { 0.0f,0.0f,0.0f };
    objInRoom["LaunchSphere" + std::to_string(n_created_balls)] = ball;
    engine.GetComponentManager()->get_component<material_cmp>(ball)->textures_[0] = *sphere_text_.get();
    physic_system_->CreateNewSphere(ball, glm::vec3(30.0f), ActorType::kDynamic, {0.1f,0.1f,1.0f}, 0.25f);
    engine.GetComponentManager()->get_component<physics_cmp>(ball)->beSleep = false;
    physic_system_->AddForce(ball, { 0.0f,0.0f,-5000000000.0f });
	n_created_balls++;

}
void PhysicsRoom::MakeWater(Engine& engine)
{
	std::string water = "water" + std::to_string(n_created_balls);
    ObjSystem sphere("../../assets/sphere.obj", engine, water, id_room, KObjectType::child);
    transform_component* transform_sphere = engine.GetComponentManager()->get_component<transform_component>(sphere.GetObjId());
    transform_sphere->scale = { 5.000f ,5.000f,5.000f };
    transform_sphere->rotation = { 0.0f,0.0f,0.0f };
	int valuex = (std::rand() % 2 == 0) ? 1 : -1;
    int valuez = (std::rand() % 2 == 0) ? 1 : -1;
    transform_sphere->position = {  valuex  * 5.0f  ,-16.000f,-1100.000f + valuez * 5.0f };
    physic_system_->CreateNewSphere(sphere.GetObjId(), { 30.0f,0.0f,0.0f }, ActorType::kDynamic, { 0.1f,0.1f,1.0f }, 0.25f);
    physic_system_->AddForce(sphere.GetObjId(), { valuex * 500000.0f ,500000.0f,valuez * 500000.0f });
    engine.GetComponentManager()->get_component<physics_cmp>(sphere.GetObjId())->beSleep = false;
    engine.GetComponentManager()->get_component<material_cmp>(sphere.GetObjId())->textures_[0] = *water_text_;
	water_vector_.push_back(sphere.GetObjId());
    n_created_balls++;

}
float tmpcounter = 0; 
void PhysicsRoom::Render(Engine& engine, size_t cameraId, bool& finalSceneActivated, RenderBase& render)
{
    transform_component* transformCamera = engine.GetComponentManager()->get_component<transform_component>(cameraId);
    camera_component* cameraComp = engine.GetComponentManager()->get_component<camera_component>(cameraId);
    //render.RenderScene(nullptr, camera, true);

    if ((transformCamera->worldposition.z <= -6950.0f) && shoot) {
        finalSceneActivated = true;
        LauchBall(engine);
        cameraComp->speed = 0.0f;
        shoot = false;
    }

    if ((transformCamera->worldposition.z <= -6950.0f) && !shoot) {
        cameraComp->speed = 1.0f;

        render.GetPostProcess("kernel")->SetActive(false);
        render.GetPostProcess("Blur")->SetActive(true);

    }

    

    if ((transformCamera->worldposition.z <= -7750.0f) && !shoot) {
        cameraComp->speed = 0.0f;

        render.GetPostProcess("Blur")->SetActive(false);

        active = false;
        Destroy(engine);
    }


    if (engine.GetMainWindow()->input.KeyIsPressed("Saltar"))
    {
        LauchBall(engine);
        PlayMusic(engine);
        active = true;
    }

    if (active) {

	    if (counter > 0.1f) {
		    MakeWater(engine);
		    counter = 0;
	    }
        if (counter2 > 10.0f) {
            if (!water_vector_.empty()) {
				int i = 0;
                for (auto entity : water_vector_) {
                    if (entity!=0) {
                        auto actor = engine.GetComponentManager()->get_component<physics_cmp>(entity);
                        if (actor) {
							physic_system_->GetScene()->removeActor(*actor->actor);
                            actor->actor->release();
                            engine.GetComponentManager()->clearAll(entity);
                            water_vector_[i] = 0;
                            i++;
                        }
                    }

                }
				water_vector_.clear();
            }
            counter2 = 0;
        }
       
        counter += static_cast<float>(engine.GetMainWindow()->GetDeltaTime());
        counter2 += static_cast<float>(engine.GetMainWindow()->GetDeltaTime());
        physic_system_->simulate();
    }
   
 

 }


PhysicsRoom::~PhysicsRoom()
{
    
}

size_t PhysicsRoom::GetId()
{
    return id_room;
}

