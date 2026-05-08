#include "DemoScene/room_music.h"
#include "Components/transform_cmp.hpp"
#include "Systems/obj_sys.h"
#include <Components/light_cmp.hpp>
#include <Components/audio_cmp.hpp>




RoomMusic::RoomMusic()
{
    isNotInDoor = true;
}

void RoomMusic::InitRoom(Engine& engine, glm::vec3 parentPos, PhongSystem phong) {

    auto waves = Program::make("../../shaders/Deferred/waves/calculate_deferred.shader");
    assert(waves);
    auto wavesprg = std::make_shared<Program>(std::move(waves.value()));

    /* --------------------------- HABITACIÓN --------------------------- */

    transform_component room_transform;
    room_transform.position = parentPos;
    room_transform.scale = { 1.0f,1.0f ,1.0f };
    room_transform.rotation = { 0.0f,0.0f ,0.0f };

    auto room = engine.GetComponentManager()->new_entity(true, "Room1", KObjectType::parent);
    engine.GetComponentManager()->set_component<transform_component>(room, room_transform);
    id_room = room;

    std::string cubeString = "../../assets/test_uvcube.fbx";
    ObjSystem floor(cubeString, engine, "floor", room, KObjectType::child);
    transform_component* tmpTransformPlatform = engine.GetComponentManager()->get_component<transform_component>(floor.GetObjId());
    tmpTransformPlatform->scale = { 5.50f ,0.1f ,1.0f };
    tmpTransformPlatform->position = { 0.0f,-200.0f,-1100.0f };
	tmpTransformPlatform->rotation = { 0.0f,90.00f,0.0f };
    objInRoom["floor"] = floor.GetObjId();

    ObjSystem doorWall(cubeString, engine, "doorWall", room, KObjectType::child);
    transform_component* doorWall_Transform = engine.GetComponentManager()->get_component<transform_component>(doorWall.GetObjId());
    doorWall_Transform->scale = { 1.2f ,0.1f ,1.2f };
    doorWall_Transform->position = { 0.0f,0.0f,-2200.0f };
    doorWall_Transform->rotation = { -90.0f,90.0f,0.0f };
    objInRoom["doorWall"] = doorWall.GetObjId();

    auto door_material = engine.GetComponentManager()->get_component<material_cmp>(doorWall.GetObjId());
    door_material->program_deferred = wavesprg;
    door_material->type = material_type::SHADER;

    ObjSystem roof(cubeString, engine, "roof", room, KObjectType::child);
    transform_component* roof_Transform = engine.GetComponentManager()->get_component<transform_component>(roof.GetObjId());
    roof_Transform->scale = { 5.5f ,0.1f ,1.0f };
    roof_Transform->position = { 0.0f,220.0f,-1100.0f };
	roof_Transform->rotation = { 0.0f,90.0f,0.0f };
    objInRoom["roof"] = roof.GetObjId();


    auto floor_material = engine.GetComponentManager()->get_component<material_cmp>(floor.GetObjId());
    auto roof_material = engine.GetComponentManager()->get_component<material_cmp>(roof.GetObjId());

    roof_material->program_deferred = wavesprg;
    roof_material->type = material_type::SHADER;

    floor_material->program_deferred = wavesprg;
    floor_material->type = material_type::SHADER;

    roof_material->comp.push_back(shader_cmp{ "u_time", T_FLOAT_1 ,0.0f });
    floor_material->comp.push_back(shader_cmp{ "u_time", T_FLOAT_1 ,0.0f });

    for (int i = 0; i < 256; i++) {
        float tmp = (float)i;
        std::string name = "samples[" + std::to_string(i) + "]";
        roof_material->comp.push_back(shader_cmp{ name, T_FLOAT_1 ,tmp });
        floor_material->comp.push_back(shader_cmp{ name, T_FLOAT_1 ,tmp });
	
    }

    ObjSystem leftWall(cubeString, engine, "leftWall", room, KObjectType::child);
    transform_component* left_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(leftWall.GetObjId());
    left_wall_transform_component->scale = { 5.5f ,0.1f ,1.0f };
    left_wall_transform_component->position = { -220.0f,18.0f,-1100.0f };
    left_wall_transform_component->rotation = { 270.000f,0.0f,-90.0f };
    auto leftWall_material = engine.GetComponentManager()->get_component<material_cmp>(leftWall.GetObjId());
   
    objInRoom["leftWall"] = leftWall.GetObjId();

    ObjSystem rightWall(cubeString, engine, "righttWall", room, KObjectType::child);
    transform_component* right_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(rightWall.GetObjId());
    right_wall_transform_component->scale = { 5.5f ,1.0f ,0.100f };
    right_wall_transform_component->position = { 220.0f,18.0f,-1100.0f };
    right_wall_transform_component->rotation = { -90.0f,-90.0f,-90.0f };
    objInRoom["rightWall"] = rightWall.GetObjId();

    auto domain = Program::make("../../shaders/Deferred/Visualizer/calculate_deferred.shader");
    assert(domain);
    auto program1 = std::make_shared<Program>(std::move(domain.value()));
    auto right_material = engine.GetComponentManager()->get_component<material_cmp>(rightWall.GetObjId());

	right_material->program_deferred = program1;
    right_material->type = material_type::SHADER;
	leftWall_material->program_deferred = program1;
	leftWall_material->type = material_type::SHADER;
    door_material->comp.push_back(shader_cmp{ "u_time", T_FLOAT_1 ,0.0f });

    for (int i = 0; i< 256; i++) {
		float tmp = (float)i ;
		std::string name = "samples[" + std::to_string(i) + "]";
        right_material->comp.push_back(shader_cmp{ name, T_FLOAT_1 ,tmp });
        leftWall_material->comp.push_back(shader_cmp{ name, T_FLOAT_1 ,tmp });
		door_material->comp.push_back(shader_cmp{ name, T_FLOAT_1 ,tmp });
    }
    right_material->comp.push_back(shader_cmp{ "scale[0]", T_FLOAT_1 ,5 });
    right_material->comp.push_back(shader_cmp{ "scale[1]", T_FLOAT_1 ,1 });


    /*---------------------FIN DE LOS PASILLOS-----------------------*/
    Texture ConcertTexture("Aluminum-Scuffed_basecolor.png", "../../assets/Texture");
    ConcertTexture.type_ = TextureType::texture_diffuse;

    ObjSystem ConcertScene1("../../assets/ConcertScene/uploads_files_2468305_ConcertScene.obj", engine, "ConcertScene1", room, KObjectType::child);
    transform_component* ConcertScene1_cmp = engine.GetComponentManager()->get_component<transform_component>(ConcertScene1.GetObjId());
    ConcertScene1_cmp->scale = { 0.12f ,0.2f ,0.2f };
    ConcertScene1_cmp->position = { 319.00f,-146.00f,-1849.00f };
    ConcertScene1_cmp->rotation = { 0.0f,0.0f,0.0f };
    objInRoom["ConcertScene1"] = ConcertScene1.GetObjId();

    engine.GetComponentManager()->get_component<material_cmp>(ConcertScene1.GetObjId())->textures_[0] = ConcertTexture;

    ObjSystem frame1("../../assets/StructureSpot/SpotlightStructure.fbx", engine, "frame1", room, KObjectType::child);
    transform_component* frame1_cmp = engine.GetComponentManager()->get_component<transform_component>(frame1.GetObjId());
    frame1_cmp->scale = { 0.5f ,0.5f ,0.5f };
    frame1_cmp->position = { -9.000,67.000,-1835.000 };
    frame1_cmp->rotation = { 0.0f,0.0f,0.0f };
    objInRoom["frame1"] = frame1.GetObjId();

    ObjSystem Spotlight1("../../assets/StructureSpot/Spotlight.fbx", engine, "Spotlight1", room, KObjectType::child);
    transform_component* frame2_cmp = engine.GetComponentManager()->get_component<transform_component>(Spotlight1.GetObjId());
    frame2_cmp->scale = { 1.0f ,1.0f,1.0f };
    frame2_cmp->position = { 80.000,52.000,-1831.000 };
    frame2_cmp->rotation = { 0.0f,0.0f,0.0f };
    objInRoom["Spotlight1"] = Spotlight1.GetObjId();


    transform_component* childTransform1 = engine.GetComponentManager()->get_component<transform_component>(Spotlight1.GetChildrens()[0]);
    childTransform1->position ={0.0f,-1.0f,15.0f};
    childTransform1->rotation = {45.0f,-4.0f,4.0f};
    int i = 0;
    for (auto spot : Spotlight1.GetChildrens()) {
        std::string name = "spot1_" + std::to_string(i);
        objInRoom[name] = spot;
        i++;
    }
    auto spot1 = phong.CreateSpotLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_3250, { 0.0f,-1.0f,0.1f }, { 1.0f,0.0f ,0.0f }, 12.5f, 35.0f);
    engine.GetComponentManager()->get_component<light_cmp>(spot1)->active_shadows =false;
    transform_component* spotTransform1 = engine.GetComponentManager()->get_component<transform_component>(spot1);
    engine.GetComponentManager()->get_component<light_cmp>(spot1)->active = false;

    spotTransform1->position = { 0.0f,-21.000f,25.000 };
    spotTransform1->parent_id = Spotlight1.GetObjId();
    objInRoom["spot1"] = spot1;
    lightsInRoom.push_back(spot1);


    ObjSystem Spotlight2("../../assets/StructureSpot/Spotlight.fbx", engine, "Spotlight2", room, KObjectType::child);
    transform_component* frame3_cmp = engine.GetComponentManager()->get_component<transform_component>(Spotlight2.GetObjId());
    frame3_cmp->scale = { 1.0f ,1.0f,1.0f };
    frame3_cmp->position = { -2.000,52.000,-1831.000 };
    frame3_cmp->rotation = { 0.0f,0.0f,0.0f };
    objInRoom["Spotlight2"] = Spotlight2.GetObjId();

    i = 0;
    for (auto spot : Spotlight2.GetChildrens()) {
		std::string name = "spot2_" + std::to_string(i);
        objInRoom[name] = spot;
        i++;
    }

    transform_component* childTransform2 = engine.GetComponentManager()->get_component<transform_component>(Spotlight2.GetChildrens()[0]);
    childTransform2->position = { 0.0f,-4.0f,15.0f };
    childTransform2->rotation = { 45.0f,0.0f,0.0f };

    auto spot2 = phong.CreateSpotLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_3250, { 0.0f,-1.0f,0.1f }, { 1.0f,0.0f ,0.0f }, 12.5f, 35.0f);
    transform_component* spotTransform2 = engine.GetComponentManager()->get_component<transform_component>(spot2);
    engine.GetComponentManager()->get_component<light_cmp>(spot2)->active_shadows = false;
    engine.GetComponentManager()->get_component<light_cmp>(spot2)->active = false;

     spotTransform2->position = { 0.0f,-21.000f,25.000 };
     spotTransform2->parent_id = Spotlight2.GetObjId();
    objInRoom["spot2"] = spot2;
    lightsInRoom.push_back(spot2);

    ObjSystem Spotlight3("../../assets/StructureSpot/Spotlight.fbx", engine, "Spotlight3", room, KObjectType::child);
    transform_component* frame4_cmp = engine.GetComponentManager()->get_component<transform_component>(Spotlight3.GetObjId());
    frame4_cmp->scale = { 1.0f ,1.0f,1.0f };
    frame4_cmp->position = { -94.000,52.000,-1831.000 };
    frame4_cmp->rotation = { 0.0f,0.0f,0.0f };
    i = 0;
    for (auto spot : Spotlight3.GetChildrens()) {
        std::string name = "spot3_" + std::to_string(i);
        objInRoom[name] = spot;
        i++;
    }

    objInRoom["Spotlight3"] = Spotlight3.GetObjId();
    transform_component* childTransform3 = engine.GetComponentManager()->get_component<transform_component>(Spotlight3.GetChildrens()[0]);
    childTransform3->position = { 0.0f,-1.0f,15.0f };
    childTransform3->rotation = { 45.0f,-4.0f,4.0f };

    auto spot3 = phong.CreateSpotLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_3250, { 0.0f,-1.0f,0.1f }, { 1.0f,0.0f ,0.0f }, 12.5f, 35.0f);
    transform_component* spotTransform3 = engine.GetComponentManager()->get_component<transform_component>(spot3);
    engine.GetComponentManager()->get_component<light_cmp>(spot3)->active_shadows = false;
    engine.GetComponentManager()->get_component<light_cmp>(spot3)->active = false;
    spotTransform3->position = { 0.0f,-21.000f,25.000 };
    spotTransform3->parent_id = Spotlight3.GetObjId();

    objInRoom["spot3"] = spot3;
    lightsInRoom.push_back(spot2);


    ObjSystem Speaker1("../../assets/Speaker2/Speaker_KRK_classic5.obj", engine, "Speaker1", room, KObjectType::child);
    transform_component* tmpTransSpeaker1 = engine.GetComponentManager()->get_component<transform_component>(Speaker1.GetObjId());
    tmpTransSpeaker1->scale = { 30.0f, 30.0f , 30.0f };
    tmpTransSpeaker1->position = { 87.000f,-124.000f,-1863.000f };
    tmpTransSpeaker1->rotation = { 0.0f,-30.000f,0.0f };
    Texture Speakertext("carbon-fiber_smooth_albedo.png", "../../assets/Speaker2");
    Speakertext.type_ = TextureType::texture_diffuse;
    i = 0;
    for (auto speaker : Speaker1.GetChildrens()) {
        std::string name = "speaker1" + std::to_string(i);
        objInRoom[name] = speaker;
        i++;
    }
	
    engine.GetComponentManager()->get_component<material_cmp>(Speaker1.GetChildrens()[4])->textures_[0]= Speakertext;
    engine.GetComponentManager()->get_component<material_cmp>(Speaker1.GetChildrens()[8])->textures_[0] = Speakertext;


    ObjSystem Speaker2("../../assets/Speaker2/Speaker_KRK_classic5.obj", engine, "Speaker2", room, KObjectType::child);
    transform_component* tmpTransSpeaker2 = engine.GetComponentManager()->get_component<transform_component>(Speaker2.GetObjId());
    tmpTransSpeaker2->scale = { 30.0f , 30.0f, 30.0f };
    tmpTransSpeaker2->position = { -87.000f,-124.000f,-1863.000f };
    tmpTransSpeaker2->rotation = { 0.0f,30.000f,0.0f };
    objInRoom["Speaker1"] = Speaker1.GetObjId();

    i = 0;
    for (auto speaker : Speaker2.GetChildrens()) {
        std::string name = "speaker2_" + std::to_string(i);
        objInRoom[name] = speaker;
		i++;
    }

    engine.GetComponentManager()->get_component<material_cmp>(Speaker2.GetChildrens()[4])->textures_[0] = Speakertext;
    engine.GetComponentManager()->get_component<material_cmp>(Speaker2.GetChildrens()[8])->textures_[0] = Speakertext;

    auto point = phong.CreatePointLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_3250);
    transform_component* pointTransform1 = engine.GetComponentManager()->get_component<transform_component>(point);
    engine.GetComponentManager()->get_component<light_cmp>(point)->active_shadows = false;
    engine.GetComponentManager()->get_component<light_cmp>(point)->active = false;
    pointTransform1->position = {0.0f,0.0f,-2011.000f };
	pointTransform1->parent_id = room;
	objInRoom["point1"] = point;
    lightsInRoom.push_back(point);


    auto poin2 = phong.CreatePointLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_3250);
    transform_component* pointTransform2 = engine.GetComponentManager()->get_component<transform_component>(poin2);
    engine.GetComponentManager()->get_component<light_cmp>(poin2)->active_shadows = false;
    engine.GetComponentManager()->get_component<light_cmp>(poin2)->active = false;
    pointTransform2->position = { 0.0f,0.0f,-932.212 };
	pointTransform2->parent_id = room;
    objInRoom["point2"] = poin2;

    lightsInRoom.push_back(poin2);

    auto poin3 = phong.CreatePointLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_3250);
    transform_component* pointTransform3 = engine.GetComponentManager()->get_component<transform_component>(poin3);
    engine.GetComponentManager()->get_component<light_cmp>(poin3)->active_shadows = false;
    engine.GetComponentManager()->get_component<light_cmp>(poin3)->active = false;

    pointTransform3->position = { 0.0f,0.0f,-651.00f };
	pointTransform3->parent_id = room;
    objInRoom["point3"] = poin3;
    lightsInRoom.push_back(poin3);

   // pointTransform1->parent_id = lampObj1.GetObjId();

    music_ = buffer_.AddAudio("../../assets/Audio/hard-trance-track-by-kris-klavenes-160024.ogg");
     //scream_buffer = buffer.AddAudio("../../assets/Audio/scream-with-echo-46585.ogg");

    auto rain = engine.GetComponentManager()->new_entity(true, "rain", KObjectType::child);
    transform_component raintransform;
    raintransform.position = { 0.0f,0.0f ,-800.515f };
	raintransform.parent_id = room;
    engine.GetComponentManager()->set_component<transform_component>(rain, raintransform);

    Texture raintxt("stylized-ice-cave-walls-albedo.png", "../../assets/Texture");
    raintxt.type_ = TextureType::texture_diffuse;

    for (int i = 0; i < n_cubes; i++) {
		std::string name = "rain" + std::to_string(i);
        ObjSystem raining("", engine, name, rain, KObjectType::child);
        transform_component* pointTransform3 = engine.GetComponentManager()->get_component<transform_component>(raining.GetObjId());
		float x = static_cast<float>((rand() % 264) - 132);
		float y = static_cast<float>((rand() % 264) - 132);
		float z = static_cast<float>((rand() % 1600) - 800);
		pointTransform3->position = { x,y,z };
		pointTransform3->scale = { 0.01f,0.01f,0.01f };
		objInRoom[name] = raining.GetObjId();
		engine.GetComponentManager()->get_component<material_cmp>(raining.GetObjId())->textures_[0] = raintxt;
	}
}

void RoomMusic::PlayMusic(Engine &engine) {

	audio_source_ = std::make_shared<AudioSource>(&engine);
   
	objInRoom["Music1"] = audio_source_->getEntity();

    auto Music1 = engine.GetComponentManager()->new_entity(true, "Music1", KObjectType::child);
    transform_component music1transform;
    music1transform.position = { 0.0f,0.0f ,-5400.0f };
    music1transform.scale = { 1.0f,1.0f ,1.0f };
    music1transform.rotation = { 0.0f,0.0f ,0.0f };
    engine.GetComponentManager()->set_component<transform_component>(Music1, music1transform);
    audio_source_->setSourceParent(Music1);
    audio_source_->activeFFT(true, buffer_.getAudioBuffer(), buffer_.getSampleRate());
    audio_source_->PlayAudio3D(music_);
    id_source_1 = audio_source_->getEntity();
}

void RoomMusic::StopMusic(Engine& engine)
{
	audio_source_->Stop();
	//engine.GetComponentManager()->clearAll(objInRoom["Music1"]);
	//engine.GetComponentManager()->clearAll(id_source_1);
	id_source_1 = 0;
	audio_source_ = nullptr;
}

void RoomMusic::Destroy(Engine& engine)
{
    for (auto entity : objInRoom) {
		engine.GetComponentManager()->clearAll(entity.second); 
    }
	objInRoom.clear();
	buffer_.getAudioBuffer().clear();
}
void RoomMusic::Render( Engine& engine, size_t cameraId,PhysicsRoom& physicsRoom, size_t ambientId)
{
    if (isActivated) {

        float time = (float)glfwGetTime();
        auto spotid = objInRoom["spot1"];
        auto spot = engine.GetComponentManager()->get_component<light_cmp>(spotid);

        auto lamp1id = objInRoom["Spotlight1"];
        auto lamptrf = engine.GetComponentManager()->get_component<transform_component>(lamp1id);

        float lamp1MovZ = abs(cos(time));
        float lamp1MovY = abs(sin(time)) * -1.0f;

        spot->direction = { 0.0f ,lamp1MovY,lamp1MovZ };
        lamptrf->rotation = { 0.0f,lamp1MovY * 50,lamp1MovZ * 50 };


        auto spot2id = objInRoom["spot2"];
        auto spot2 = engine.GetComponentManager()->get_component<light_cmp>(spot2id);

        auto lamp2id = objInRoom["Spotlight2"];
        auto lamp2trf = engine.GetComponentManager()->get_component<transform_component>(lamp2id);

        float lamp2MovZ = abs(cos(time));
        spot2->direction = { 0.0f , -1.0f,lamp2MovZ };
        lamp2trf->rotation = { lamp2MovZ * 50 * -1.0f, 0.0f,0.0f };


        auto spot3id = objInRoom["spot3"];
        auto spot3 = engine.GetComponentManager()->get_component<light_cmp>(spot3id);

        auto lamp3id = objInRoom["Spotlight3"];
        auto lamp3trf = engine.GetComponentManager()->get_component<transform_component>(lamp3id);

        float lamp3MovZ = abs(cos(time - 3.141516f));
        float lamp3MovY = abs(sin(time - 3.141516f)) * -1.0f;

        spot3->direction = { 0.0f ,lamp3MovY,lamp3MovZ };
        lamp3trf->rotation = { 0.0f,lamp3MovY * 50,lamp3MovZ * 50 };

        auto right = objInRoom["rightWall"];
        auto right_material = engine.GetComponentManager()->get_component<material_cmp>(right);
        audio_component* source1 = nullptr;
        if (id_source_1 != 0)
            source1 = engine.GetComponentManager()->get_component <audio_component>(id_source_1);
        auto roof = objInRoom["roof"];

        transform_component* transformCamera = engine.GetComponentManager()->get_component<transform_component>(cameraId);
        transform_component* door_position = engine.GetComponentManager()->get_component<transform_component>(objInRoom["doorWall"]);
        camera_component* cameraComp = engine.GetComponentManager()->get_component<camera_component>(cameraId);


        if ((transformCamera->worldposition.z <= -5405.0f) && isNotInDoor) {

            door_position->position.y--;

            counter += static_cast<float>(engine.GetMainWindow()->GetDeltaTime());
            cameraComp->speed = 0.0f;

            engine.GetComponentManager()->get_component<light_cmp>(ambientId)->specular_strength = 0.8f ;
        }

        if (counter >= 15.0f) {
            physicsRoom.active = true;
            //StopMusic(engine);
            isNotInDoor = false;
            cameraComp->speed = 1.0f;
            isActivated = false;
            physicsRoom.PlayMusic(engine);
            Destroy(engine);
            return;
        }



        auto roof_material = engine.GetComponentManager()->get_component<material_cmp>(roof);
       
        auto leftWall_material = engine.GetComponentManager()->get_component<material_cmp>(objInRoom["leftWall"]);
       
        auto door_material = engine.GetComponentManager()->get_component<material_cmp>(objInRoom["doorWall"]);
        auto floor_material = engine.GetComponentManager()->get_component<material_cmp>(objInRoom["floor"]);

        if (source1) {
            for (int i = 0; i < 256; i++) {
                if (!source1->fftbuffer.empty()) {
                    right_material->comp[i].float_value = source1->fftbuffer[i];
                    roof_material->comp[i+1].float_value = source1->fftbuffer[i];
                    floor_material->comp[i+1].float_value = source1->fftbuffer[i];
                    leftWall_material->comp[i].float_value = source1->fftbuffer[i];
                    door_material->comp[i+1].float_value = source1->fftbuffer[i];
                }
            }
            roof_material->comp[0].float_value = static_cast<float>(glfwGetTime());
        }

        for (int i = 0; i < n_cubes; i++) {
            std::string name = "rain" + std::to_string(i);
            auto rain = objInRoom[name];
            auto rain_transform = engine.GetComponentManager()->get_component<transform_component>(rain);
            float x = rain_transform->position.x;
            float y = rain_transform->position.y;
            float z = rain_transform->position.z;
            if (y < -150.0f) {
                y = 191.000f;
            }

            float speed = static_cast<float>((1 + rand() % 3));
            rain_transform->position = { x,y - speed,z };
        }

        engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point3"])->color = { rand() % 64 ,rand() % 64,rand() % 64 };
        engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point2"])->color = { rand() % 64 ,rand() % 64,rand() % 64 };
    }
    


}

RoomMusic::~RoomMusic()
{
    
}

size_t RoomMusic::GetId()
{
    return id_room;
}

