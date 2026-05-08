
#include "Components/render_cmp.hpp"
#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"
#include "Core/basic_sources.hpp"
#include "Systems/camera_sys.h"
#include "Systems/obj_sys.h"
#include "Systems/obj_threads.h"
#include "Systems/phongsystem.h"
#include "Systems/transform_sys.h"
#include "Systems/Audio/audio_buffer.hpp"
#include "Systems/Audio/audio_source.hpp"
#include "Systems/Audio/audio_sys.hpp"
#include "Systems/Render/render_deferred.h"
#include "Systems/Render/render_forward.h"
#include "DemoScene/room_demo_scene.h"
#include "DemoScene/room_TV.h"
#include "DemoScene/room_music.h"
#include "DemoScene/physics_room.h"
#include <Components/light_cmp.hpp>



int main(int, char**) {
    Engine engine;

    JobsSystem myJS;

    //ObjThread test(&myJS, engine);
    //test.makeObj("../../assets/pointLightScene/deathCat/CatTurn.obj", "Pepa");




    KM_DEBUG("KM_Graphics v{}.{}", 0, 1)

    PhongSystem phong(&engine);
    //phong.CreateAmbientLight(1.0f);

    CameraSystem camera_system(&engine);
    // First camera
    size_t first = camera_system.CreateCamera();
    size_t second = camera_system.CreateCamera();
   //engine.ActiveGameScene(second);




    auto tmp_second = engine.GetComponentManager()->get_component<camera_component>(second);
    auto tmp_second_position = engine.GetComponentManager()->get_component<transform_component>(second);
    tmp_second->isActivated_ = true;
    tmp_second_position->position = glm::vec3(0.0f, -5.0f, 1020.0f);
    tmp_second_position->rotation = glm::vec3(-90.0f, 0.0f, 0.0f);
    tmp_second->farPlane = 10000.0f;
    tmp_second->farPlane = 1000.0f;
    tmp_second->speed = 0.5f;
    //tmp_second ->can_move = false;

    //tmp_second->can_move = false;
    auto tmp_first = engine.GetComponentManager()->get_component<camera_component>(first);

    Basic_Source::InitBasicSources(); 
    Room directionalRoom;
    Room spotRoom;
    Room pointRoom;
    Room finalRoom;
    RoomTV tvRoom;
    RoomMusic musicRoom;
    PhysicsRoom physicsRoom;



    RenderDeferred render(engine);

	float time;
	time = 0.0f;
	

	AudioDevice::get();
    AudioSystem audio_system(&engine);
    AudioSource audio_source(&engine);
    physicsRoom.InitRoom(engine,  glm::vec3{ 0.0f,0.0f ,-5600.0f });
    directionalRoom.InitDirectionalRoom(engine, phong, glm::vec3{ 0.0f,0.0f ,0.0f }, second, 0.5f);
    spotRoom.InitSpotRoom(engine, phong, glm::vec3{ 0.0f,0.0f ,-208.0f }, glm::vec3{ 0.2f,0.2f ,0.2f }, second, 0.5f);
    pointRoom.InitPointRoom(engine, phong, glm::vec3{ 0.0f,0.0f ,-648.0f }, glm::vec3{ 0.2f,0.2f ,0.2f });
    finalRoom.InitFinalRoom(engine, phong, glm::vec3{ 0.0f,0.0f ,-8000.0f }, glm::vec3{ 0.2f,0.2f ,0.2f });
    tvRoom.InitRoom(engine, camera_system, glm::vec3{ 0.0f,0.0f ,-1200.0f }, phong);
    musicRoom.InitRoom(engine, glm::vec3{ 0.0f,0.0f ,-3400.0f },phong);
    engine.SetMainCamera(second);

    tmp_second = engine.GetComponentManager()->get_component<camera_component>(second);
    tmp_second_position = engine.GetComponentManager()->get_component<transform_component>(second);

    auto ambiententity = phong.CreateAmbientLight(0.1f);

    render.SetSkybox({ "../../assets/skybox/right.jpg",
"../../assets/skybox/left.jpg",
"../../assets/skybox/top.jpg",
"../../assets/skybox/bottom.jpg",
"../../assets/skybox/front.jpg",
"../../assets/skybox/back.jpg" });
    render.GetSkybox()->setActive(true);
    size_t threadCat = 0;

    render.GetPostProcess("kernel")->SetActive(false);
    render.GetPostProcess("Blur")->SetActive(false);
    render.GetPostProcess("Negative")->SetActive(false);

    float walkCounter = 0.0f;

    while (!engine.isDone()) {
        engine.GetMainWindow()->Update();
        if(walkCounter >= 25.0f)
        tmp_second_position->position.z -= (tmp_second->speed * static_cast<float>(engine.GetMainWindow()->GetDeltaTime())) * 35.0f;
        else {
            walkCounter += static_cast<float>(engine.GetMainWindow()->GetDeltaTime()) ;
        }
        //threadCat = test.entitiesMap["Pepa"];

        if (threadCat != 0) {

            auto transfomDeathCat = engine.GetComponentManager()->get_component<transform_component>(threadCat);

            transfomDeathCat->position.z = 300.0f;
        }

        TransformSystem(&engine);
        camera_system.UpdateCamera();
        camera_system.UpdateCameraPosition();
		
        render.RenderScene(nullptr, second , true);
        float time = (float)glfwGetTime();
        //test.checkFutures();
        physicsRoom.Render(engine, second,finalRoom.isActivated,render);
        tvRoom.Render(render, engine, second,musicRoom);
        directionalRoom.RenderDirectionalRoom(engine,second,spotRoom);
        spotRoom.RenderSpotRoom(engine,second, pointRoom);
        finalRoom.RenderFinalRoom(engine,second, render);
        pointRoom.RenderPointRoom(engine, second, tvRoom, ambiententity);
        audio_system.Update();
        musicRoom.Render(engine,second, physicsRoom,ambiententity);

        engine.GetMainWindow()->Render();
    }
    return 0;
}
