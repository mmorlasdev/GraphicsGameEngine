#include "DemoScene/room_TV.h"
#include "Components/transform_cmp.hpp"
#include "Systems/obj_sys.h"
#include <Components/light_cmp.hpp>
#include <Components/audio_cmp.hpp>




RoomTV::RoomTV()
{
	tv1_buffer = std::make_shared<FrameBuffer>();
	tv2_buffer = std::make_shared<FrameBuffer>();
	tv3_buffer = std::make_shared<FrameBuffer>();
	tv4_buffer = std::make_shared<FrameBuffer>();
}

void RoomTV::InitRoom(Engine& engine, CameraSystem& camera_system, glm::vec3 parentPos, PhongSystem phong) {

    Texture concreteText("prueba.png", "../../assets");
    concreteText.type_ = TextureType::texture_diffuse;
    Texture wallText("wall.png", "../../assets/Texture");
    wallText.type_ = TextureType::texture_diffuse;
    Texture lampText("lamp.png", "../../assets/Texture");
    lampText.type_ = TextureType::texture_diffuse;
    /* --------------------------- HABITACIÓN --------------------------- */

    transform_component room_transform;
    room_transform.position = parentPos;
    room_transform.scale = { 1.0f,1.0f ,1.0f };
    room_transform.rotation = { 0.0f,0.0f ,0.0f };

    auto room = engine.GetComponentManager()->new_entity(true, "RoomTV", KObjectType::parent);
    engine.GetComponentManager()->set_component<transform_component>(room, room_transform);

    id_room = room;

    std::string cubeString = "../../assets/test_uvcube.fbx";
    ObjSystem floor(cubeString, engine, "floor", room, KObjectType::child);
    transform_component* tmpTransformPlatform = engine.GetComponentManager()->get_component<transform_component>(floor.GetObjId());
    tmpTransformPlatform->scale = { 5.0f ,0.1f ,5.5f };
    tmpTransformPlatform->position = { 0.0f,-200.0f,-1100.0f };
    objInRoom["floor"] = floor.GetObjId();

    auto floor_material = engine.GetComponentManager()->get_component<material_cmp>(floor.GetObjId());

    floor_material->textures_[0] = concreteText;

    ObjSystem roof(cubeString, engine, "roof", room, KObjectType::child);
    transform_component* roof_Transform = engine.GetComponentManager()->get_component<transform_component>(roof.GetObjId());
    roof_Transform->scale = { 5.0f ,0.1f ,5.5f };
    roof_Transform->position = { 0.0f,220.0f,-1100.0f };
    objInRoom["roof"] = roof.GetObjId();
    auto roof_material = engine.GetComponentManager()->get_component<material_cmp>(roof.GetObjId());
    roof_material->textures_[0] = concreteText;

    ObjSystem leftWall(cubeString, engine, "leftWall", room, KObjectType::child);
    transform_component* left_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(leftWall.GetObjId());
    left_wall_transform_component->scale = { 5.0f ,0.1f ,5.5f };
    left_wall_transform_component->position = { -220.0f,18.0f,-1100.0f };
    left_wall_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    auto leftWall_material = engine.GetComponentManager()->get_component<material_cmp>(leftWall.GetObjId());
    leftWall_material->textures_[0] = wallText;
    objInRoom["leftWall"] = leftWall.GetObjId();

    ObjSystem rightWall(cubeString, engine, "righttWall", room, KObjectType::child);
    transform_component* right_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(rightWall.GetObjId());
    right_wall_transform_component->scale = { 5.0f ,0.1f ,5.5f };
    right_wall_transform_component->position = { 220.0f,18.0f,-1100.0f };
    right_wall_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    objInRoom["rightWall"] = rightWall.GetObjId();

    auto right_material = engine.GetComponentManager()->get_component<material_cmp>(rightWall.GetObjId());
    right_material->textures_[0] = wallText;

    ObjSystem creep("../../assets/Creep.fbx", engine, "creep", room, KObjectType::child);
    transform_component* creep_transform_component = engine.GetComponentManager()->get_component<transform_component>(creep.GetObjId());
    creep_transform_component->scale = { 0.5f ,0.5f ,0.5f };
    creep_transform_component->position = { -2.000,-181.000,-2143.000 };
    creep_transform_component->rotation = { 0.0f,0.0f,0.0f };
    objInRoom["creep"] = creep.GetObjId();
     engine.GetComponentManager()->get_component<scene_object_cmp>(creep.GetObjId())->active = false;

    Texture creepText("Creep_BaseColor.png", "../../assets/Texture");
    creepText.type_ = TextureType::texture_diffuse;

    auto creep_material = engine.GetComponentManager()->get_component<material_cmp>(creep.GetObjId());
    creep_material->textures_[0] = creepText;

    ObjSystem waterdispenser("../../assets/WaterDispenser/WaterDispenser.fbx", engine, "water dispenser", room, KObjectType::child);
    transform_component* waterdispenser_transform_component = engine.GetComponentManager()->get_component<transform_component>(waterdispenser.GetObjId());
    waterdispenser_transform_component->scale = { 1.0f ,1.0f,1.0f };
    waterdispenser_transform_component->position = { 176.00f,-172.000f,-1581.00f };
    waterdispenser_transform_component->rotation = {-90.0f,0.0f,-90.00f };
    objInRoom["waterdispenser"] = waterdispenser.GetObjId();
    int i = 0;
    for (auto speaker : waterdispenser.GetChildrens()) {
        std::string name = "waterdispenser" + std::to_string(i);
        objInRoom[name] = speaker;
        i++;
    }
    Texture waterText("WatereDispenserLow_Dispenser_BaseColor.png", "../../assets/WaterDispenser");
    waterText.type_ = TextureType::texture_diffuse;
    Texture waterText2("Dispenser_WaterJug_BaseColor.png", "../../assets/WaterDispenser");
    waterText.type_ = TextureType::texture_diffuse;
    auto watervector = waterdispenser.GetChildrens();
    auto water = engine.GetComponentManager()->get_component<material_cmp>(watervector[0]);
    transform_component* water2tra = engine.GetComponentManager()->get_component<transform_component>(watervector[0]);
	water2tra->position = { -46.000,-6.000f,145.000f };
    water2tra->rotation = { 180.000,0,0};

    water->textures_[0] = waterText2;
    auto water2 = engine.GetComponentManager()->get_component<material_cmp>(watervector[1]);
    water2->textures_[0] = waterText;
    ObjSystem TableAutops("../../assets/AutopsTable/AutposTable.fbx", engine, "AutposTable", room, KObjectType::child);
    transform_component* TableAutops_transform_component = engine.GetComponentManager()->get_component<transform_component>(TableAutops.GetObjId());
	 i = 0;
    for (auto speaker : TableAutops.GetChildrens()) {
        std::string name = "TableAutops" + std::to_string(i);
        objInRoom[name] = speaker;
        i++;
    }
    TableAutops_transform_component->scale = { 1.0f ,1.0f ,1.0f };
    TableAutops_transform_component->position = { -156.000f,-181.000,-634.000};
    TableAutops_transform_component->rotation = { -90.0f,0.0f,-90.031f };
    objInRoom["AutposTable"] = TableAutops.GetObjId();

    Texture TableAutopsText("TableLow_Table_BaseColor.png", "../../assets/AutopsTable");
    TableAutopsText.type_ = TextureType::texture_diffuse;
    Texture TableAutopsText2("TableLow_Faucet_Disposal_BaseColor.png", "../../assets/AutopsTable");
    TableAutopsText2.type_ = TextureType::texture_diffuse;
	auto tablevector = TableAutops.GetChildrens();
    auto table = engine.GetComponentManager()->get_component<material_cmp>(tablevector[0]);
	table->textures_[0] = TableAutopsText2;
    auto table2 = engine.GetComponentManager()->get_component<material_cmp>(tablevector[1]);
    table2->textures_[0] = TableAutopsText;
    
    /* --------------------------- PANTALLAS --------------------------- */

    ObjSystem Pantalla1(cubeString, engine, "Pantalla1", room, KObjectType::child);
    transform_component* Pantalla1_transform_component = engine.GetComponentManager()->get_component<transform_component>(Pantalla1.GetObjId());
    Pantalla1_transform_component->scale = { 0.5f ,0.5f ,0.1f };
    Pantalla1_transform_component->position = { 100.0f,-100.000,-2183.0f };
    Pantalla1_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    objInRoom["Pantalla1"] = Pantalla1.GetObjId();

    ObjSystem Pantalla2(cubeString, engine, "Pantalla2", room, KObjectType::child);
    transform_component* Pantalla2_transform_component = engine.GetComponentManager()->get_component<transform_component>(Pantalla2.GetObjId());
    Pantalla2_transform_component->scale = { 0.5f ,0.5f ,0.1f };
    Pantalla2_transform_component->position = { -100.0f,-100.000,-2183.0f };
    Pantalla2_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    objInRoom["Pantalla2"] = Pantalla2.GetObjId();

    ObjSystem Pantalla3(cubeString, engine, "Pantalla3", room, KObjectType::child);
    transform_component* Pantalla3_transform_component = engine.GetComponentManager()->get_component<transform_component>(Pantalla3.GetObjId());
    Pantalla3_transform_component->scale = { 0.5f ,0.5f ,0.1f };
    Pantalla3_transform_component->position = { -100.0f,100.0f,-2183.0f };
    Pantalla3_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    objInRoom["Pantalla3"] = Pantalla3.GetObjId();

    ObjSystem Pantalla4(cubeString, engine, "Pantalla4", room, KObjectType::child);
    transform_component* Pantalla4_transform_component = engine.GetComponentManager()->get_component<transform_component>(Pantalla4.GetObjId());
    Pantalla4_transform_component->scale = { 0.5f ,0.5f ,0.1f };
    Pantalla4_transform_component->position = { 100.0f,100.0f,-2183.0f };
    Pantalla4_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    objInRoom["Pantalla4"] = Pantalla4.GetObjId();

    std::string lampString = "../../assets/DemoScene/lamp2/Octagonal_concrete_lamp2.obj";
    /* --------------------------- LAMPARAS --------------------------- */
    ObjSystem lampObj1(lampString, engine, "Lamp1", room, KObjectType::child);

	for (auto child : lampObj1.GetChildrens())
	{
        auto lampmaterial = engine.GetComponentManager()->get_component<material_cmp>(child);
        lampmaterial->textures_[0] = lampText;
	}
	 i = 0;
	for (auto speaker : lampObj1.GetChildrens()) {
		std::string name = "lampObj1" + std::to_string(i);
		objInRoom[name] = speaker;
		i++;
	}

    transform_component* lampTransform1 = engine.GetComponentManager()->get_component<transform_component>(lampObj1.GetObjId());
    lampTransform1->position = { 0.0f,200.0f,-650.0f };
    lampTransform1->scale = { 400.0f,150.0f,400.0f };
    objInRoom["lampObj1"] = lampObj1.GetObjId();

    ObjSystem lampObj2(lampString, engine, "Lamp2", room, KObjectType::child);
    for (auto child : lampObj2.GetChildrens())
    {
        auto lampmaterial = engine.GetComponentManager()->get_component<material_cmp>(child);
        lampmaterial->textures_[0] = lampText;
    }
    i = 0;
    for (auto speaker : lampObj2.GetChildrens()) {
        std::string name = "lampObj2" + std::to_string(i);
        objInRoom[name] = speaker;
        i++;
    }
    transform_component* lampTransform2 = engine.GetComponentManager()->get_component<transform_component>(lampObj2.GetObjId());
    lampTransform2->position = { 0.0f,200.0f,-1589.0f };
    lampTransform2->scale = { 400.0f,150.0f,400.0f };
    objInRoom["lampObj2"] = lampObj2.GetObjId();

    auto spot1 = phong.CreateSpotLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_3250, { 0.0f,-1.0f,0.1f }, { 1.0f,0.0f ,0.0f }, 12.5f, 35.0f);
    transform_component* spotTransform1 = engine.GetComponentManager()->get_component<transform_component>(spot1);
    spotTransform1->position = { 0.0f,- 100.0f,0.0f};
    spotTransform1->parent_id = lampObj1.GetObjId();
    engine.GetComponentManager()->get_component<light_cmp>(spot1)->active = false;

    objInRoom["spot1"] = spot1;

    lightsInRoom.push_back(spot1);

    auto spot2 = phong.CreateSpotLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_3250, { 0.0f,-1.0f,0.1f }, { 1.0f,0.0f ,0.0f }, 12.5f, 35.0f);
    transform_component* spotTransform2 = engine.GetComponentManager()->get_component<transform_component>(spot2);
    spotTransform2->position = { lampTransform2->worldposition.x,lampTransform2->worldposition.y - 100.0f,lampTransform2->worldposition.z };
    engine.GetComponentManager()->get_component<light_cmp>(spot2)->active = false;

    spotTransform2->parent_id = lampObj2.GetObjId();
    objInRoom["spot2"] = spot2;
    lightsInRoom.push_back(spot2);


    auto point = phong.CreatePointLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_3250);
    objInRoom["point1"] = point;
    transform_component* pointTransform1 = engine.GetComponentManager()->get_component<transform_component>(point);
    engine.GetComponentManager()->get_component<light_cmp>(point)->active_shadows = false;
    engine.GetComponentManager()->get_component<light_cmp>(point)->active=false;
    pointTransform1->position = {0.0f,0.0f,-2011.000f };
    lightsInRoom.push_back(point);

   // pointTransform1->parent_id = lampObj1.GetObjId();

    tv1_buffer->CreateBuffer(1024, 1024, FrameType::kColorAndDepth);
    tv2_buffer->CreateBuffer(1024, 1024, FrameType::kColorAndDepth);
    tv3_buffer->CreateBuffer(1024, 1024, FrameType::kColorAndDepth);
    tv4_buffer->CreateBuffer(1024, 1024, FrameType::kColorAndDepth);

    Texture tv1_tecture(tv1_buffer->GetTexture());
    tv1_tecture.type_ = TextureType::texture_diffuse;
    Texture tv2_tecture(tv2_buffer->GetTexture());
    tv2_tecture.type_ = TextureType::texture_diffuse;
    Texture tv3_tecture(tv3_buffer->GetTexture());
    tv3_tecture.type_ = TextureType::texture_diffuse;
    Texture tv4_tecture(tv4_buffer->GetTexture());
    tv4_tecture.type_ = TextureType::texture_diffuse;

    auto tv1_material = engine.GetComponentManager()->get_component<material_cmp>(Pantalla1.GetObjId());
    auto tv2_material = engine.GetComponentManager()->get_component<material_cmp>(Pantalla2.GetObjId());
    auto tv3_material = engine.GetComponentManager()->get_component<material_cmp>(Pantalla3.GetObjId());
    auto tv4_material = engine.GetComponentManager()->get_component<material_cmp>(Pantalla4.GetObjId());

    tv1_material->textures_[0] = tv1_tecture;
    tv2_material->textures_[0] = tv2_tecture;
    tv3_material->textures_[0] = tv3_tecture;
    tv4_material->textures_[0] = tv4_tecture;

    camera1 = camera_system.CreateCamera();
    objInRoom["camera"] = camera1;
    auto camera1cmp = engine.GetComponentManager()->get_component<camera_component>(camera1);
    auto camera1postion = engine.GetComponentManager()->get_component<transform_component>(camera1);

    camera1cmp->isActivated_ = true;
	camera1cmp->farPlane = 4000.0f;
	camera1postion->position = { -112.000f,171.000f, -1180.0f };
    camera1postion->rotation = { 104.700f,215.800f,91.100f };

    camera2 = camera_system.CreateCamera();
    auto camera2cmp = engine.GetComponentManager()->get_component<camera_component>(camera2);
    auto camera2postion = engine.GetComponentManager()->get_component<transform_component>(camera2);
    camera2cmp->isActivated_ = true;
	camera2cmp->farPlane = 4000.0f;
    camera2postion->position = { -149.000f,165.000f,-3333.0f };
    camera2postion->rotation = { -97.700f,-155.000f,90.000f };
    objInRoom["camera2"] = camera2;

    camera3 = camera_system.CreateCamera();
    auto camera3cmp = engine.GetComponentManager()->get_component<camera_component>(camera3);
    auto camera3postion = engine.GetComponentManager()->get_component<transform_component>(camera3);
    camera3postion->position = { 161.000f,169.000f,-1180.000f };
    camera3postion->rotation = { -106.500f,-5.400f,87.900f };
    camera3cmp->farPlane = 4000.0f;
    camera3cmp->isActivated_ = true;
    objInRoom["camera3"] = camera3;

    camera4 = camera_system.CreateCamera();
    auto camera4cmp = engine.GetComponentManager()->get_component<camera_component>(camera4);
    auto camera4postion = engine.GetComponentManager()->get_component<transform_component>(camera4);
    camera4postion->position = { 195.000f,168.000f,-3333.000f };
    camera4postion->rotation = { 111.300f,-15.000f,86.000f };
    camera4cmp->farPlane = 4000.0f;
    camera4cmp->isActivated_ = true;
    objInRoom["camera4"] = camera4;
    music_bufer = buffer.AddAudio("../../assets/Audio/terror.ogg");
    scream_buffer = buffer.AddAudio("../../assets/Audio/scream-with-echo-46585.ogg");
}

void RoomTV::Render(RenderBase& render, Engine& engine,size_t camera, RoomMusic& spotRoom)
{
    if (isActivated) {
        render.RenderScene(tv1_buffer, camera1, false);
        render.RenderScene(tv2_buffer, camera2, false);
        render.RenderScene(tv3_buffer, camera3, false);
        render.RenderScene(tv4_buffer, camera4, false);
        auto cameramain = engine.GetComponentManager()->get_component<transform_component>(camera);
        auto cameraCmp = engine.GetComponentManager()->get_component<camera_component>(camera);

        if (cameramain->position.z < -3350.0f) {
            
            isActivated = false;
            spotRoom.PlayMusic(engine);
            spotRoom.isActivated = true;
            StopMusic(engine);
            for (auto lights : spotRoom.lightsInRoom)
            {
                engine.GetComponentManager()->get_component<light_cmp>(lights)->active = true;
            }
            Destroy(engine);
            return;
        }


        if (cameramain->position.z<-2500.0f && !inPosition) {
            inPosition = true;
            engine.GetComponentManager()->get_component<scene_object_cmp>(objInRoom["creep"])->active = true;
            render.GetPostProcess("kernel")->SetActive(true);

            if (playScream) {

                PlayScream(engine);
                playScream = false;
                cameraCmp->speed = 0.0f;
            }
        }
        if (inPosition && counter < 2) {

            
            counter += static_cast<float>(engine.GetMainWindow()->GetDeltaTime());
        }
        else {
            engine.GetComponentManager()->get_component<scene_object_cmp>(objInRoom["creep"])->active = false;
            cameraCmp->speed = 1.0f;
            render.GetPostProcess("kernel")->SetActive(false);

        }

        float time = (float)glfwGetTime();
        auto spotid = objInRoom["spot1"];
        auto spot = engine.GetComponentManager()->get_component<light_cmp>(spotid);
        float lamp1mov = cos(time);
        auto lamp1id = objInRoom["lampObj1"];
        auto lamptrf = engine.GetComponentManager()->get_component<transform_component>(lamp1id);
        spot->direction = { lamp1mov ,-1.0f,0.0f };
        lamptrf->rotation = { 0.0f,0.0f,lamp1mov * 50 };

        auto spot2id = objInRoom["spot2"];
        auto spot2 = engine.GetComponentManager()->get_component<light_cmp>(spot2id);
        auto lamp21id = objInRoom["lampObj2"];
        auto lamp2trf = engine.GetComponentManager()->get_component<transform_component>(lamp21id);

        float lamp2mov = cos(time - 3.141516f);
        spot2->direction = { lamp2mov ,-1.0f,0.0f };
        lamp2trf->rotation = { 0.0f,0.0f,lamp2mov * 50 };
    }
}

void RoomTV::PlayMusic(Engine& engine)
{
    audio_source_= std::make_shared<AudioSource >(&engine);
    objInRoom["audio1"] = audio_source_->getEntity();
    audio_source_->PlayAudio2D(music_bufer);
}

void RoomTV::StopMusic(Engine& engine)
{
	audio_source_->Stop();
}

void RoomTV::PlayScream(Engine& engine)
{
	AudioSource audio_source(&engine);
	audio_source.PlayAudio2D(scream_buffer);
    objInRoom["audio2"] = audio_source.getEntity();

}

void RoomTV::Destroy(Engine& engine)
{
    auto audio1 = engine.GetComponentManager()->get_component<audio_component>(objInRoom["audio1"]);
    audio1->audiobuffer.clear();
	audio1->calc_fft = false;
	audio1->fftbuffer.clear();
    audio1->buffer_ = 0;
	auto audio2 = engine.GetComponentManager()->get_component<audio_component>(objInRoom["audio2"]);
    audio2->audiobuffer.clear();
    audio2->calc_fft = false;
    audio2->fftbuffer.clear();
    audio2->buffer_ = 0;
	buffer.getAudioBuffer().clear();
    
    for (auto entity : objInRoom) {
        engine.GetComponentManager()->clearAll(entity.second);
    }
    objInRoom.clear();
}

RoomTV::~RoomTV()
{
    
}

size_t RoomTV::GetId()
{
    return id_room;
}
