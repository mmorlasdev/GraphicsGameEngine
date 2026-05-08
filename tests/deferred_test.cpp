
#include "Components/render_cmp.hpp"
#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"
#include "Core/basic_sources.hpp"
#include "Systems/camera_sys.h"
#include "Systems/obj_sys.h"
#include "Systems/phongsystem.h"
#include "Systems/transform_sys.h"
#include "Systems/Audio/audio_buffer.hpp"
#include "Systems/Audio/audio_source.hpp"
#include "Systems/Audio/audio_sys.hpp"
#include "Systems/Render/render_deferred.h"
#include "Systems/Render/render_forward.h"
#include "Systems/physic_sys.hpp"
#include <Components/light_cmp.hpp>
#include <DemoScene/room_TV.h>
#include <DemoScene/room_music.h>
#include <DemoScene/physics_room.h>





int main(int, char**) {
    Engine engine;

    KM_DEBUG("KM_Graphics v{}.{}", 0, 1)

    PhongSystem phong(&engine);
	phong.CreateAmbientLight(0.5f);
    CameraSystem camera_system(&engine);
	auto first = camera_system.CreateCamera();
    Basic_Source::InitBasicSources();
  
    // First camera
  
  //  engine.ActiveGameScene(second);

	auto tmp_second = engine.GetComponentManager()->get_component<camera_component>(first)->farPlane = 30000.0f;

    //RenderSystem render(engine);

	
   // auto vector =  render.GetPostProcess();
    RenderDeferred render(engine);
	render.SetSkybox({ "../../assets/skybox/right.jpg",
        "../../assets/skybox/left.jpg",
        "../../assets/skybox/top.jpg", 
        "../../assets/skybox/bottom.jpg", 
        "../../assets/skybox/front.jpg", 
        "../../assets/skybox/back.jpg" });
	render.GetSkybox()->setActive(true);

    auto domain = Program::make("../../shaders/light2.shader");
    assert(domain);
	auto program1 = std::make_shared<Program>(std::move(domain.value()));

    auto unicorn = Program::make("../../shaders/pruebas/unicorn.shader");
    assert(unicorn);
    auto program2 = std::make_shared<Program>(std::move(unicorn.value()));
    
	AudioDevice::get();

	AudioBuffer buffer;
    AudioSystem audio_system(&engine);

	auto audio = buffer.AddAudio("../../assets/Audio/test_mono.ogg");
    AudioBuffer buffer2;
    auto audio2 = buffer2.AddAudio("../../assets/Audio/test2.ogg");

	AudioSource audio_source(&engine);


   // audio_source.setSourceParent(s.GetObjId());
   // audio_source.PlayAudio2D(audio);
	//audio_source.activeFFT(true, buffer.getAudioBuffer(), buffer.getSampleRate());
   // AudioSource audio_source2(&engine);
   // audio_source2.setSourceParent(catInput.GetObjId());
    //audio_source2.PlayAudio3D(audio);
    //engine.ActiveGameScene(second);
    engine.GetMainWindow()->input.AddAction("Saltar", PhisicalInput::Space);

    std::shared_ptr<FrameBuffer> prueba = std::make_shared<FrameBuffer>();
    prueba->CreateBuffer(1024, 1024, FrameType::kColorAndDepth);

   // auto monomaterial = engine.GetComponentManager()->get_component<material_cmp>(s.GetObjId());
   // monomaterial->type = material_type::DEFAULT;
    Texture prueba_texture(prueba->GetTexture());
    prueba_texture.type_ = TextureType::texture_diffuse;
  //  monomaterial->textures_[0] = prueba_texture;
    bool active_post = false;
    bool tmp = false;   

 //   std::string cubeString = "../../assets/cube.obj";
 //   ObjSystem autoCube(cubeString, engine, "cube2");
 //   transform_component* tmpTransformPlatform = engine.GetComponentManager()->get_component<transform_component>(autoCube.GetObjId());
 //   tmpTransformPlatform->scale = {1.0f ,1.0f ,1.0f };
 //   tmpTransformPlatform->position = { 0.0f,20.0f,0.0f };

 //   ObjSystem autoCube3(cubeString, engine, "cube3");
 //   transform_component* tmpTransformPlatform2 = engine.GetComponentManager()->get_component<transform_component>(autoCube3.GetObjId());
 //   tmpTransformPlatform2->scale = { 20.0f ,01.0f ,20.0f };
 //   tmpTransformPlatform2->position = { 0.0f,-10.0f,0.0f };
 //   tmpTransformPlatform2->rotation = { 0.0f,.0f,0.0f };

	//std::string sphereString = "../../assets/sphere.obj";
 //   ObjSystem sphere(sphereString, engine, "sphere");
 //   transform_component* transform_sphere = engine.GetComponentManager()->get_component<transform_component>(sphere.GetObjId());
 //   transform_sphere->scale = { 1.0f ,1.0f,1.0f };
 //   transform_sphere->position = { 0.0f,0,2.0f };
 //   transform_sphere->rotation = { 0.0f,0.0f,0.0f };

	//

 //   auto material_floor = engine.GetComponentManager()->get_component<material_cmp>(autoCube3.GetObjId());


 //   float time;
 //   time = 0.0f;
 //   material_floor->program_forward = program1;
 //   //material->program_deferred = program1;
 //   material_floor->type = material_type::SHADER;
 //   material_floor->comp.push_back(shader_cmp{ "u_time", T_FLOAT_1 ,&time});
	//float scale[2] = { 2.0f,2.0f};
 //   material_floor->comp.push_back(shader_cmp{ "u_resolution.x", T_FLOAT_1 ,&scale[0]});
 //   material_floor->comp.push_back(shader_cmp{ "u_resolution.y", T_FLOAT_1 ,&scale[1] });


 //   PhysicSystem physic_system(engine);
 //  // physic_system.CreateNewPlane();
	//physic_system.CreateNewBox(autoCube.GetObjId(), ActorType::kDynamic);
	//physic_system.CreateNewSphere(sphere.GetObjId(), ActorType::kDynamic);
 //   physic_system.CreateNewBox(autoCube3.GetObjId(), ActorType::kStatic);
    RoomTV room_tv;
	RoomMusic room_music;
    PhysicsRoom room;
	room_music.PlayMusic(engine);
	//room.InitRoom(engine, { 0.0f,0.0f,0.0f }, phong);
	//room_music.InitRoom(engine,  { 0.0f,0.0f,0.0f }, phong);
  //  room_music.PlayMusic(engine);

    //room_tv.InitRoom(engine, camera_system, { 0.0f,0.0f,0.0f }, phong);
    while (!engine.isDone()) {
        engine.GetMainWindow()->Update();
        if (engine.GetMainWindow()->input.KeyIsPressed("Saltar"))
        {
		//	physic_system.AddForce(sphere.GetObjId(), {0.0f, 0.0, 10000.0f});
           /* if (tmp) {
                audio_source.PlayAudio2D(audio);
            }else{
                audio_system.PlayWithCrossfade(audio_source, audio2, 5.0f);
            }*/
			tmp = !tmp;
        }
       //material->textures_[0] = prueba->GetTexture();

       // 
        TransformSystem(&engine);
        camera_system.UpdateCamera();
        camera_system.UpdateCameraPosition();

        float time = (float)glfwGetTime();
      //  material_floor->comp[0].float_value = &time;
       // material_floor->comp[1].float_value = &scale[0];
       // material_floor->comp[2].float_value = &scale[1];
		room.Render(engine);
        audio_system.Update();
       // room_music.Render(engine);
        render.RenderScene(nullptr,0,false);
		//room_tv.Render(render,engine, first);
        engine.GetMainWindow()->Render();
       // render.RenderScene(prueba, second, active_post);

    }
    return 0;
}
