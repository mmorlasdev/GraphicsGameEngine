#include "DemoScene/room_demo_scene.h"
#include "Components/transform_cmp.hpp"
#include <Components/light_cmp.hpp>
#include <Components/camera_cmp.hpp>



Room::Room()
{
    id_room = 0;
    counter = 0;
    counterInPoint = 0.0f;
    isNotInDoor = true;
}

void Room::DeleteRoom(Engine& engine) {
    for (const auto& pair : objInRoom) {
        isActivated = false;
        engine.GetComponentManager()->clearAll(pair.second);
    }
}

void Room::PlayMusic(Engine& engine)
{
    audio_source_ = std::make_shared<AudioSource >(&engine);
    objInRoom["audio1"] = audio_source_->getEntity();
    audio_source_->PlayAudio2D(music_);
    audio_source_->setGain(0.4f);
}

void Room::StopMusic(Engine& engine)
{
    audio_source_->Stop();

}

void Room::InitSpotRoom(Engine& engine, PhongSystem& phong, glm::vec3 parentPos, glm::vec3 scaleParent, size_t cameraId, float speedCamera) {
    Texture concreteText("grossFloor.png", "../../assets/Texture");
    concreteText.type_ = TextureType::texture_diffuse;
    Texture wallText("darktiles.png", "../../assets/Texture");
    wallText.type_ = TextureType::texture_diffuse;
    Texture metalText("metal.png", "../../assets/directionalLightScene");
    metalText.type_ = TextureType::texture_diffuse;
    Texture lampText("lamp.png", "../../assets/Texture");
    lampText.type_ = TextureType::texture_diffuse;

    transform_component room_transform;
    room_transform.position = parentPos;
    room_transform.scale = scaleParent;
    room_transform.rotation = { 0.0f,0.0f ,0.0f };

    auto room = engine.GetComponentManager()->new_entity(true, "RoomSpot", KObjectType::parent);
    engine.GetComponentManager()->set_component<transform_component>(room, room_transform);
    id_room = room;

    std::string cubeString = "../../assets/test_uvcube.fbx";
    ObjSystem floor(cubeString, engine, "floorSpot", room, KObjectType::child);
    transform_component* tmpTransformPlatform = engine.GetComponentManager()->get_component<transform_component>(floor.GetObjId());
    tmpTransformPlatform->scale = { 1.0f ,0.1f ,5.5f };
    tmpTransformPlatform->position = { 0.0f,-200.0f,-1100.0f };
    objInRoom["floor"] = floor.GetObjId();

    auto floor_material = engine.GetComponentManager()->get_component<material_cmp>(floor.GetObjId());

    floor_material->textures_[0] = concreteText;


    ObjSystem doorWall(cubeString, engine, "doorWallSpot", room, KObjectType::child);
    transform_component* doorWall_transform_component = engine.GetComponentManager()->get_component<transform_component>(doorWall.GetObjId());
    doorWall_transform_component->scale = { 1.0f ,0.1f ,1.0f };
    doorWall_transform_component->position = { -1.0f,18.0f,-2200.0f };
    doorWall_transform_component->rotation = { 0.0f,90.0f,-90.0f };
    objInRoom["doorWallSpot"] = doorWall.GetObjId();
    auto doorWall_material = engine.GetComponentManager()->get_component<material_cmp>(doorWall.GetObjId());
    doorWall_material->textures_[0] = wallText;

    ObjSystem roof(cubeString, engine, "roofSpot", room, KObjectType::child);
    transform_component* roof_Transform = engine.GetComponentManager()->get_component<transform_component>(roof.GetObjId());
    roof_Transform->scale = { 1.0f ,0.1f ,5.5f };
    roof_Transform->position = { 0.0f,220.0f,-1100.0f };
    objInRoom["roof"] = roof.GetObjId();

    auto roof_material = engine.GetComponentManager()->get_component<material_cmp>(roof.GetObjId());
    roof_material->textures_[0] = wallText;



    ObjSystem leftWall(cubeString, engine, "leftWallSpot", room, KObjectType::child);
    transform_component* left_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(leftWall.GetObjId());
    left_wall_transform_component->scale = { 1.0f ,0.1f ,5.5f };
    left_wall_transform_component->position = { -220.0f,18.0f,-1100.0f };
    left_wall_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    objInRoom["leftWall"] = leftWall.GetObjId();
    auto leftWall_material = engine.GetComponentManager()->get_component<material_cmp>(leftWall.GetObjId());
    leftWall_material->textures_[0] = wallText;

    ObjSystem rightWall(cubeString, engine, "righttWallSpot", room, KObjectType::child);
    transform_component* right_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(rightWall.GetObjId());
    right_wall_transform_component->scale = { 1.0f ,0.1f ,5.5f };
    right_wall_transform_component->position = { 220.0f,18.0f,-1100.0f };
    right_wall_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    objInRoom["righttWall"] = rightWall.GetObjId();

    auto right_material = engine.GetComponentManager()->get_component<material_cmp>(rightWall.GetObjId());
    right_material->textures_[0] = wallText;

    std::string lampString = "../../assets/DemoScene/lamp2/Octagonal_concrete_lamp2.obj";


    ObjSystem lampObj1(lampString, engine, "Lamp1Spot", room, KObjectType::child);
    transform_component* lampTransform1 = engine.GetComponentManager()->get_component<transform_component>(lampObj1.GetObjId());
    lampTransform1->position = { 0.0f,200.0f,-650.0f };
    lampTransform1->scale = { 400.0f,150.0f,400.0f };



    objInRoom["lamp1"] = lampObj1.GetObjId();
    int i = 0;
    for (auto lamp : lampObj1.GetChildrens()) {
        std::string name = "lampObj1" + std::to_string(i);
        objInRoom[name] = lamp;

        auto lampmaterial = engine.GetComponentManager()->get_component<material_cmp>(lamp);
        lampmaterial->textures_[0] = lampText;
        i++;
    }


    auto spot1 = phong.CreateSpotLight({ 0.0f,-175.000f ,520.000f }, Attenuation::Att_600, { 0.0f,-1.0f,0.1f }, { 1.0f,0.0f ,0.0f }, 12.5f, 35.0f);
    transform_component* spotTransform1 = engine.GetComponentManager()->get_component<transform_component>(spot1);
    spotTransform1->position = { 0.0f,-175.000f ,520.000f};
    spotTransform1->parent_id = lampObj1.GetObjId();
    objInRoom["spot1"] = spot1;

    engine.GetComponentManager()->get_component<light_cmp>(spot1)->active = false;

    auto point1 = phong.CreatePointLight({ 0.0f,-181.000f ,520.000f }, Attenuation::Att_100, { 1.0f,0.0f ,0.0f });
    transform_component* pointTransform1 = engine.GetComponentManager()->get_component<transform_component>(point1);
    pointTransform1->parent_id = lampObj1.GetObjId();
    objInRoom["point1"] = point1;
    engine.GetComponentManager()->get_component<light_cmp>(point1)->active = false;


    ObjSystem lampObj2(lampString, engine, "Lamp2Spot", room, KObjectType::child);
    transform_component* lampTransform2 = engine.GetComponentManager()->get_component<transform_component>(lampObj2.GetObjId());
    objInRoom["lamp2"] = lampObj2.GetObjId();

    for (auto lamp : lampObj2.GetChildrens()) {
        std::string name = "lampObj2" + std::to_string(i);
        objInRoom[name] = lamp;
        auto lampmaterial = engine.GetComponentManager()->get_component<material_cmp>(lamp);
        lampmaterial->textures_[0] = lampText;
        i++;

    }

    lampTransform2->position = { -150.0f,200.0f,-1400.0f };
    lampTransform2->rotation = { 0.0f,0.0f,45.0f };
    lampTransform2->scale = { 400.0f,150.0f,400.0f };

    auto spot2 = phong.CreateSpotLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_600, { 0.0f,-1.0f,0.1f }, { 0.0f,1.0f ,0.0f }, 12.5f, 35.0f);
    transform_component* spotTransform2 = engine.GetComponentManager()->get_component<transform_component>(spot2);
    spotTransform2->position = { 182.00f,-170.0f,1112.0f};
    spotTransform2->parent_id = lampObj2.GetObjId();
    engine.GetComponentManager()->get_component<light_cmp>(spot2)->active = false;
    objInRoom["spot2"] = spot2;

    auto point2 = phong.CreatePointLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_100, { 0.0f,1.0f ,0.0f });
    transform_component* pointTransform2 = engine.GetComponentManager()->get_component<transform_component>(point2);
    engine.GetComponentManager()->get_component<light_cmp>(point2)->active_shadows = false;
    pointTransform2->position = { 136.0f,-174.0f,1121.0f};
    pointTransform2->parent_id = lampObj2.GetObjId();
    objInRoom["point2"] = point2;
    engine.GetComponentManager()->get_component<light_cmp>(point2)->active = false;


    std::string a = "../../assets/suzanne.obj";
    ObjSystem suzanne(a, engine, "SuzzaneSpot", room, KObjectType::child);
    transform_component* tmpTransformsuzzane = engine.GetComponentManager()->get_component<transform_component>(suzanne.GetObjId());
    objInRoom["monkey1"] = suzanne.GetObjId();

    auto suzanne_material = engine.GetComponentManager()->get_component<material_cmp>(suzanne.GetObjId());
    suzanne_material->textures_[0] = metalText;

    tmpTransformsuzzane->position = { -140.0f,-35.0f,-1400.0f };
    tmpTransformsuzzane->rotation = { 0.0f,90.0f,0.0f };
    tmpTransformsuzzane->scale = { 50.0f,50.0f,50.0f };


    ObjSystem suzanne2(a, engine, "Suzzane2Spot", room, KObjectType::child);
    transform_component* tmpTransformsuzzane2 = engine.GetComponentManager()->get_component<transform_component>(suzanne2.GetObjId());
    objInRoom["monkey2"] = suzanne2.GetObjId();

    auto suzanne2_material = engine.GetComponentManager()->get_component<material_cmp>(suzanne2.GetObjId());
    suzanne2_material->textures_[0] = metalText;

    tmpTransformsuzzane2->position = { 140.0f,-35.0f,-1400.0f };
    tmpTransformsuzzane2->rotation = { 0.0f,-90.0f,0.0f };
    tmpTransformsuzzane2->scale = { 50.0f,50.0f,50.0f };

    ObjSystem lampObj3(lampString, engine, "Lamp3Spot", room, KObjectType::child);
    transform_component* lampTransform3 = engine.GetComponentManager()->get_component<transform_component>(lampObj3.GetObjId());

    lampTransform3->position = { 150.0f,200.0f,-1400.0f };
    lampTransform3->scale = { 400.0f,150.0f,400.0f };
    lampTransform3->rotation = { 0.0f,0.0f,-45.0f };

    objInRoom["lamp3"] = lampObj3.GetObjId();

    for (auto lamp : lampObj3.GetChildrens()) {
        std::string name = "lampObj3" + std::to_string(i);
        objInRoom[name] = lamp;
        auto lampmaterial = engine.GetComponentManager()->get_component<material_cmp>(lamp);
        lampmaterial->textures_[0] = lampText;
        i++;

    }


    auto spot3 = phong.CreateSpotLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_600, { 0.0f,-1.0f,0.1f }, { 0.0f,0.0f ,1.0f }, 12.5f, 35.0f);
    transform_component* spotTransform3 = engine.GetComponentManager()->get_component<transform_component>(spot3);
    spotTransform3->position = { -182.00f,-170.0f,1112.0f };
    spotTransform3->parent_id = lampObj3.GetObjId();
    engine.GetComponentManager()->get_component<light_cmp>(spot3)->active = false;

    objInRoom["spot3"] = spot3;

    auto point3 = phong.CreatePointLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_100, { 0.0f,0.0f ,1.0f });
    transform_component* pointTransform3 = engine.GetComponentManager()->get_component<transform_component>(point3);
    engine.GetComponentManager()->get_component<light_cmp>(point3)->active_shadows = false;
    pointTransform3->position = { -136.0f,-174.0f,1121.0f };
    pointTransform3->parent_id = lampObj3.GetObjId();
    objInRoom["point3"] = point3;
    engine.GetComponentManager()->get_component<light_cmp>(point3)->active = false;



    ObjSystem lampObj4(lampString, engine, "Lamp4Spot", room, KObjectType::child);
    transform_component* lampTransform4 = engine.GetComponentManager()->get_component<transform_component>(lampObj4.GetObjId());
    lampTransform4->position = { 0.0f,200.0f,-2000.0f };
    lampTransform4->scale = { 400.0f,150.0f,400.0f };

    objInRoom["lamp4"] = lampObj4.GetObjId();
    for (auto lamp : lampObj4.GetChildrens()) {
        std::string name = "lampObj4" + std::to_string(i);
        objInRoom[name] = lamp;
        auto lampmaterial = engine.GetComponentManager()->get_component<material_cmp>(lamp);
        lampmaterial->textures_[0] = lampText;
        i++;

    }

    auto spot4 = phong.CreateSpotLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_600, { 0.0f,-1.0f,0.1f }, { 1.0f,0.0f ,0.0f }, 12.5f, 35.0f);
    transform_component* spotTransform4 = engine.GetComponentManager()->get_component<transform_component>(spot4);
    spotTransform4->position = { 0.0f,-175.0f,1600.0f };
    spotTransform4->parent_id = lampObj4.GetObjId();
    engine.GetComponentManager()->get_component<light_cmp>(spot4)->active = false;

    objInRoom["spot4"] = spot4;

    auto point4 = phong.CreatePointLight({ 0.0f,0.0f ,0.0f }, Attenuation::Att_100, { 1.0f,0.0f ,0.0f });
    transform_component* pointTransform4 = engine.GetComponentManager()->get_component<transform_component>(point4);
    pointTransform4->position = { 0.0f,- 180.0f,1600.0f};
    pointTransform4->parent_id = lampObj4.GetObjId();
    objInRoom["point4"] = point4;
    engine.GetComponentManager()->get_component<light_cmp>(point4)->active = false;
    engine.GetComponentManager()->get_component<camera_component>(cameraId)->speed = speedCamera;
    music_ = buffer_.AddAudio("../../assets/Audio/thriller.ogg");

    isActivated = false;
}


void Room::InitFinalRoom(Engine& engine, PhongSystem& phong, glm::vec3 parentPos, glm::vec3 scaleParent) {

    auto planetShader = Program::make("../../shaders/Deferred/planet2/calculate_deferred.shader");
    assert(planetShader);
    auto planetprg = std::make_shared<Program>(std::move(planetShader.value()));


    auto planet3Shader = Program::make("../../shaders/Deferred/planet3/calculate_deferred.shader");
    assert(planet3Shader);
    auto planet3prg = std::make_shared<Program>(std::move(planet3Shader.value()));

    auto planet4Shader = Program::make("../../shaders/Deferred/planet4/calculate_deferred.shader");
    assert(planet4Shader);
    auto planet4prg = std::make_shared<Program>(std::move(planet4Shader.value()));


    auto sunShader = Program::make("../../shaders/Deferred/sun/calculate_deferred.shader");
    assert(sunShader);
    auto sunprg = std::make_shared<Program>(std::move(sunShader.value()));

    Texture concreteText("concrete_Text.jpg", "../../assets");
    concreteText.type_ = TextureType::texture_diffuse;
    Texture wallText("wall.png", "../../assets/Texture");
    wallText.type_ = TextureType::texture_diffuse;
    Texture metalText("metal.png", "../../assets/directionalLightScene");
    metalText.type_ = TextureType::texture_diffuse;
    Texture lampText("lamp.png", "../../assets/Texture");
    lampText.type_ = TextureType::texture_diffuse;
    Texture earthText("2k_earth_daymap.jpeg", "../../assets/Texture");
    earthText.type_ = TextureType::texture_diffuse;

    transform_component room_transform;
    room_transform.position = parentPos;
    room_transform.scale = scaleParent;
    room_transform.rotation = { 0.0f,0.0f ,0.0f };

    auto room = engine.GetComponentManager()->new_entity(true, "FinalRoom", KObjectType::parent);
    engine.GetComponentManager()->set_component<transform_component>(room, room_transform);
    id_room = room;
    std::string planet = "../../assets/sphere.obj";

    ObjSystem mainPlanet(planet, engine, "mainPlanet", room, KObjectType::child);
    transform_component* transformMainPlanet = engine.GetComponentManager()->get_component<transform_component>(mainPlanet.GetObjId());
    transformMainPlanet->scale = { 100.0f ,100.0f ,100.0f };
    transformMainPlanet->position = { 0.0f,0.0f,0.0f };
    objInRoom["mainPlanet"] = mainPlanet.GetObjId();

    auto earth_material = engine.GetComponentManager()->get_component<material_cmp>(mainPlanet.GetObjId());

    earth_material->textures_[0] = earthText;

    earth_material->program_deferred = sunprg;
    earth_material->type = material_type::SHADER;
    earth_material->comp.push_back(shader_cmp{ "u_time", T_FLOAT_1 ,0.0f });


    ObjSystem planet2(planet, engine, "planet2", mainPlanet.GetObjId(), KObjectType::child);
    transform_component* transformPlanet2 = engine.GetComponentManager()->get_component<transform_component>(planet2.GetObjId());
    transformPlanet2->scale = { 0.75f ,0.75f ,0.75f };
    transformPlanet2->position = { 6.0f,0.0f,0.0f };
    objInRoom["planet2"] = planet2.GetObjId();
    auto planet2_material = engine.GetComponentManager()->get_component<material_cmp>(planet2.GetObjId());
    planet2_material->textures_[0] = earthText;

    planet2_material->program_deferred = planetprg;
    planet2_material->type = material_type::SHADER;
    planet2_material->comp.push_back(shader_cmp{ "u_time", T_FLOAT_1 ,0.0f });

    ObjSystem moonPlanet2(planet, engine, "moonPlanet2", planet2.GetObjId(), KObjectType::child);
    transform_component* transformmoonPlanet2 = engine.GetComponentManager()->get_component<transform_component>(moonPlanet2.GetObjId());
    transformmoonPlanet2->scale = { 0.15f ,0.15f ,0.15f };
    transformmoonPlanet2->position = { 1.50f,0.0f,1.50f };
    objInRoom["moonPlanet2"] = moonPlanet2.GetObjId();
    auto moonPlanet2_material = engine.GetComponentManager()->get_component<material_cmp>(moonPlanet2.GetObjId());
    moonPlanet2_material->textures_[0] = earthText;


    ObjSystem planet3(planet, engine, "planet3", mainPlanet.GetObjId(), KObjectType::child);
    transform_component* transformplanet3 = engine.GetComponentManager()->get_component<transform_component>(planet3.GetObjId());
    transformplanet3->scale = { 0.5f ,0.5f ,0.5f };
    transformplanet3->position = { -3.0f,0.0f,2.50f };
    objInRoom["planet3"] = planet3.GetObjId();
    auto planet3_material = engine.GetComponentManager()->get_component<material_cmp>(planet3.GetObjId());
    planet3_material->textures_[0] = earthText;

    planet3_material->program_deferred = planet3prg;
    planet3_material->type = material_type::SHADER;
    planet3_material->comp.push_back(shader_cmp{ "u_time", T_FLOAT_1 ,0.0f });


    ObjSystem moonPlanet3(planet, engine, "moonPlanet3", planet3.GetObjId(), KObjectType::child);
    transform_component* transformmoonPlanet3 = engine.GetComponentManager()->get_component<transform_component>(moonPlanet3.GetObjId());
    transformmoonPlanet3->scale = { 0.25f ,0.25f ,0.25f };
    transformmoonPlanet3->position = { -1.50f,2.0f,0.0f };
    objInRoom["moonPlanet3"] = moonPlanet3.GetObjId();
    auto moonPlanet3_material = engine.GetComponentManager()->get_component<material_cmp>(moonPlanet3.GetObjId());
    moonPlanet3_material->textures_[0] = earthText;

    ObjSystem moon2Planet3(planet, engine, "moon2Planet3", planet3.GetObjId(), KObjectType::child);
    transform_component* transformmoon2Planet3 = engine.GetComponentManager()->get_component<transform_component>(moon2Planet3.GetObjId());
    transformmoon2Planet3->scale = { 0.25f ,0.25f ,0.25f };
    transformmoon2Planet3->position = { 1.5f,-2.0f,0.0f };
    objInRoom["moon2Planet3"] = moon2Planet3.GetObjId();
    auto moon2Planet3_material = engine.GetComponentManager()->get_component<material_cmp>(moon2Planet3.GetObjId());
    moon2Planet3_material->textures_[0] = earthText;

    //job.add ()
    ObjSystem planet4(planet, engine, "planet4", mainPlanet.GetObjId(), KObjectType::child);
    transform_component* transformplanet4 = engine.GetComponentManager()->get_component<transform_component>(planet4.GetObjId());
    transformplanet4->scale = { 0.25f ,0.25f ,0.25f };
    transformplanet4->position = { 0.0f,0.0f,6.0f };
    objInRoom["planet4"] = planet4.GetObjId();
    auto planet4_material = engine.GetComponentManager()->get_component<material_cmp>(planet4.GetObjId());
    planet4_material->textures_[0] = earthText;

    planet4_material->program_deferred = planet4prg;
    planet4_material->type = material_type::SHADER;
    planet4_material->comp.push_back(shader_cmp{ "u_time", T_FLOAT_1 ,0.0f });


    ObjSystem planet5(planet, engine, "planet5", mainPlanet.GetObjId(), KObjectType::child);
    transform_component* transformPlanet5= engine.GetComponentManager()->get_component<transform_component>(planet5.GetObjId());
    transformPlanet5->scale = { 0.75f ,0.75f ,0.75f };
    transformPlanet5->position = { -3.0f,0.0f,-3.0f };
    objInRoom["planet5"] = planet5.GetObjId();
    auto planet5_material = engine.GetComponentManager()->get_component<material_cmp>(planet5.GetObjId());
    planet5_material->textures_[0] = earthText;

    isActivated = false;
}

void Room::InitDirectionalRoom(Engine& engine, PhongSystem& phong, glm::vec3 parentPos, size_t cameraId, float speedCamera) {
    Texture concreteText("concrete_Text.jpg", "../../assets");
    Texture woodText("door.png", "../../assets/directionalLightScene/door");
    Texture metalText("metal.png", "../../assets/directionalLightScene");
    Texture vegetationText("vegetation.png", "../../assets/directionalLightScene");
    Texture pagodaText("marble.png", "../../assets/directionalLightScene");
    concreteText.type_ = TextureType::texture_diffuse;
    woodText.type_ = TextureType::texture_diffuse;
    metalText.type_ = TextureType::texture_diffuse;
    vegetationText.type_ = TextureType::texture_diffuse;
    pagodaText.type_ = TextureType::texture_diffuse;

    transform_component room_transform;
    room_transform.position = parentPos;
    room_transform.scale = { 0.2f,0.2f ,0.2f };
    room_transform.rotation = { 0.0f,0.0f ,0.0f };

    auto room = engine.GetComponentManager()->new_entity(true, "RoomDirectional", KObjectType::parent);
    engine.GetComponentManager()->set_component<transform_component>(room, room_transform);
    id_room = room;

    std::string cubeString = "../../assets/test_uvcube.fbx";
    ObjSystem floor(cubeString, engine, "floorDirectional", room, KObjectType::child);
    transform_component* tmpTransformPlatform = engine.GetComponentManager()->get_component<transform_component>(floor.GetObjId());
    tmpTransformPlatform->scale = { 5.0f ,0.1f ,5.5f };
    tmpTransformPlatform->position = { 0.0f,-200.0f,-1100.0f };
    objInRoom["floor"] = floor.GetObjId();

    auto floor_material = engine.GetComponentManager()->get_component<material_cmp>(floor.GetObjId());
    floor_material->textures_[0] = concreteText;

    ObjSystem doorWall(cubeString, engine, "doorWallDirectional", room, KObjectType::child);
    transform_component* doorWall_transform_component = engine.GetComponentManager()->get_component<transform_component>(doorWall.GetObjId());
    doorWall_transform_component->scale = { 1.0f ,0.1f ,1.0f };
    doorWall_transform_component->position = { -1.0f,18.0f,-1060.0f };
    doorWall_transform_component->rotation = { 0.0f,90.0f,-90.0f };
    objInRoom["doorWallDirectional"] = doorWall.GetObjId();
    auto doorWall_material = engine.GetComponentManager()->get_component<material_cmp>(doorWall.GetObjId());
    doorWall_material->textures_[0] = concreteText;


    std::string a = "../../assets/suzanne.obj";
    std::string doorString = "../../assets/directionalLightScene/door/10057_wooden_door_v3_iterations-2.obj";

    ObjSystem suzanne(a, engine, "SuzzaneDirectional", room, KObjectType::child);
    transform_component* tmpTransformsuzzane = engine.GetComponentManager()->get_component<transform_component>(suzanne.GetObjId());
    objInRoom["monkey1"] = suzanne.GetObjId();

    tmpTransformsuzzane->position = { -200.0f,-124.0f,-215.0f };
    tmpTransformsuzzane->rotation = { 0.0f,90.0f,45.0f };
    tmpTransformsuzzane->scale = { 50.0f,50.0f,50.0f };

    auto suzanne1_material = engine.GetComponentManager()->get_component<material_cmp>(suzanne.GetObjId());
    suzanne1_material->textures_[0] = metalText;

    ObjSystem suzanne2(a, engine, "Suzzane2Directional", room, KObjectType::child);
    transform_component* tmpTransformsuzzane2 = engine.GetComponentManager()->get_component<transform_component>(suzanne2.GetObjId());
    objInRoom["monkey2"] = suzanne2.GetObjId();

    tmpTransformsuzzane2->position = { 150.0f,40.0f,-150.0f };
    tmpTransformsuzzane2->rotation = { 0.0f,-90.0f,0.0f };
    tmpTransformsuzzane2->scale = { 50.0f,50.0f,50.0f };

    auto suzanne2_material = engine.GetComponentManager()->get_component<material_cmp>(suzanne2.GetObjId());
    suzanne2_material->textures_[0] = metalText;

    ObjSystem suzanne3(a, engine, "Suzzane3Directional", room, KObjectType::child);
    transform_component* tmpTransformsuzzane3 = engine.GetComponentManager()->get_component<transform_component>(suzanne3.GetObjId());
    objInRoom["monkey3"] = suzanne3.GetObjId();

    tmpTransformsuzzane3->position = { 0.0f,200.0f,-1007.0f };
    tmpTransformsuzzane3->rotation = { 0.0f,0.0f,0.0f };
    tmpTransformsuzzane3->scale = { 50.0f,50.0f,50.0f };

    auto suzanne3_material = engine.GetComponentManager()->get_component<material_cmp>(suzanne3.GetObjId());
    suzanne3_material->textures_[0] = metalText;

    std::string pagodaString = "../../assets/pointLightScene/pagoda_pillar/pagoda_pillar.obj";

    ObjSystem pagodaL1(pagodaString, engine, "pagodaL1Point", room, KObjectType::child);
    transform_component* transforpagodaL1 = engine.GetComponentManager()->get_component<transform_component>(pagodaL1.GetObjId());
    objInRoom["pagodaL1"] = pagodaL1.GetObjId();
    transforpagodaL1->position = { -200.0f,-188.0f,0.0f };
    transforpagodaL1->rotation = { -45.0f,0.0f,0.0f };
    transforpagodaL1->scale = { 100.0f,100.0f,100.0f };

    auto pagodaL1_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaL1.GetObjId());
    pagodaL1_material->textures_[0] = pagodaText;

    ObjSystem pagodaL2(pagodaString, engine, "pagodaL2Spot", room, KObjectType::child);
    transform_component* transforpagodaL2 = engine.GetComponentManager()->get_component<transform_component>(pagodaL2.GetObjId());
    objInRoom["pagodaL2"] = pagodaL2.GetObjId();
    transforpagodaL2->position = { 160.0f,-180.0f,-150.0f };
    transforpagodaL2->scale = { 100.0f,100.0f,100.0f };

    auto pagodaL2_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaL2.GetObjId());
    pagodaL2_material->textures_[0] = pagodaText;

    ObjSystem pagodaL3(pagodaString, engine, "pagodaL3Spot", room, KObjectType::child);
    transform_component* transforpagodaL3 = engine.GetComponentManager()->get_component<transform_component>(pagodaL3.GetObjId());
    objInRoom["pagodaL3"] = pagodaL3.GetObjId();
    transforpagodaL3->position = { -160.0f,-180.0f,-300.0f };
    transforpagodaL3->scale = { 100.0f,100.0f,100.0f };
    transforpagodaL3->rotation = { 0.0f,0.0f,-80.0f };

    auto pagodaL3_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaL3.GetObjId());
    pagodaL3_material->textures_[0] = pagodaText;

    ObjSystem pagodaR1(pagodaString, engine, "pagodaR1Spot", room, KObjectType::child);
    transform_component* transforpagodaR1 = engine.GetComponentManager()->get_component<transform_component>(pagodaR1.GetObjId());
    objInRoom["pagodaR1"] = pagodaR1.GetObjId();
    transforpagodaR1->position = { 160.0f,-200.0f,-450.0f };
    transforpagodaR1->scale = { 100.0f,100.0f,100.0f };
    transforpagodaR1->rotation = { 0.0f,0.0f,60.0f };

    auto pagodaR1_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaR1.GetObjId());
    pagodaR1_material->textures_[0] = pagodaText;

    ObjSystem pagodaR2(pagodaString, engine, "pagodaR2Spot", room, KObjectType::child);
    transform_component* transforpagodaR2 = engine.GetComponentManager()->get_component<transform_component>(pagodaR2.GetObjId());
    objInRoom["pagodaR2"] = pagodaR2.GetObjId();
    transforpagodaR2->position = { -160.0f,-180.0f,-600.0f };
    transforpagodaR2->scale = { 100.0f,100.0f,100.0f };

    auto pagodaR2_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaR2.GetObjId());
    pagodaR2_material->textures_[0] = pagodaText;

    ObjSystem pagodaR3(pagodaString, engine, "pagodaR3Spot", room, KObjectType::child);
    transform_component* transforpagodaR3 = engine.GetComponentManager()->get_component<transform_component>(pagodaR3.GetObjId());
    objInRoom["pagodaR3"] = pagodaR3.GetObjId();
    transforpagodaR3->position = { 160.0f,-180.0f,-750.0f };
    transforpagodaR3->scale = { 100.0f,100.0f,100.0f };
    transforpagodaR3->rotation = { 0.0f,0.0f,0.0f };

    auto pagodaR3_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaR3.GetObjId());
    pagodaR3_material->textures_[0] = pagodaText;

    transform_component* transformCamera = engine.GetComponentManager()->get_component<transform_component>(cameraId);
    transformCamera->position = {0.0f, -5.0f,70.0f};
    

    auto directional = phong.CreateDirectionalLight({ 0.5f,-0.5f,0.0f }, { 0.014f, 0.045f, 0.279f, 1.000f });
    objInRoom["directional"] = directional;

    isActivated = true;

}

void Room::InitPointRoom(Engine& engine, PhongSystem& phong, glm::vec3 parentPos, glm::vec3 scaleParent) {
    Texture concreteText("old_wood.png", "../../assets/Texture");
    Texture pagodaText("marble.png", "../../assets/directionalLightScene");
    Texture wallText("artDeco.png", "../../assets/Texture");
    Texture appleText("red.png", "../../assets/Texture");
    Texture wineText("bottleglass.jpg", "../../assets/Texture");
    Texture boneText("bone.jpg", "../../assets/Texture");

    concreteText.type_ = TextureType::texture_diffuse;
    pagodaText.type_ = TextureType::texture_diffuse;
    wallText.type_ = TextureType::texture_diffuse;
    appleText.type_ = TextureType::texture_diffuse;
    wineText.type_ = TextureType::texture_diffuse;
    boneText.type_ = TextureType::texture_diffuse;

    transform_component room_transform;
    room_transform.position = parentPos;
    room_transform.scale = scaleParent;
    room_transform.rotation = { 0.0f,0.0f ,0.0f };

    auto room = engine.GetComponentManager()->new_entity(true, "RoomPoint", KObjectType::parent);
    engine.GetComponentManager()->set_component<transform_component>(room, room_transform);
    id_room = room;

    std::string cubeString = "../../assets/test_uvcube.fbx";
    ObjSystem floor(cubeString, engine, "floorPoint", room, KObjectType::child);
    transform_component* tmpTransformPlatform = engine.GetComponentManager()->get_component<transform_component>(floor.GetObjId());
    tmpTransformPlatform->scale = { 1.0f ,0.1f ,5.5f };
    tmpTransformPlatform->position = { 0.0f,-200.0f,-1100.0f };
    objInRoom["floor"] = floor.GetObjId();

    auto floor_material = engine.GetComponentManager()->get_component<material_cmp>(floor.GetObjId());

    floor_material->textures_[0] = concreteText;

    ObjSystem roof(cubeString, engine, "roofPoint", room, KObjectType::child);
    transform_component* roof_Transform = engine.GetComponentManager()->get_component<transform_component>(roof.GetObjId());
    roof_Transform->scale = { 1.0f ,0.1f ,5.5f };
    roof_Transform->position = { 0.0f,220.0f,-1100.0f };
    objInRoom["roof"] = roof.GetObjId();

    auto roof_material = engine.GetComponentManager()->get_component<material_cmp>(roof.GetObjId());
    roof_material->textures_[0] = wallText;


    ObjSystem doorWall(cubeString, engine, "doorWallPoint", room, KObjectType::child);
    transform_component* doorWall_transform_component = engine.GetComponentManager()->get_component<transform_component>(doorWall.GetObjId());
    doorWall_transform_component->scale = { 1.0f, 1.0f ,0.1f };
    doorWall_transform_component->position = { -1.0f,18.0f,-2210.0f };
    doorWall_transform_component->rotation = { 0.0f,0.0f,0.0f };
    objInRoom["doorWallPoint"] = doorWall.GetObjId();
    auto doorWall_material = engine.GetComponentManager()->get_component<material_cmp>(doorWall.GetObjId());
    doorWall_material->textures_[0] = wallText;


    ObjSystem leftWall(cubeString, engine, "leftWallPoint", room, KObjectType::child);
    transform_component* left_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(leftWall.GetObjId());
    left_wall_transform_component->scale = { 1.0f ,0.1f ,5.5f };
    left_wall_transform_component->position = { -220.0f,18.0f,-1100.0f };
    left_wall_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    objInRoom["leftWall"] = leftWall.GetObjId();
    auto leftWall_material = engine.GetComponentManager()->get_component<material_cmp>(leftWall.GetObjId());
    leftWall_material->textures_[0] = wallText;

    ObjSystem rightWall(cubeString, engine, "rightWallPoint", room, KObjectType::child);
    transform_component* right_wall_transform_component = engine.GetComponentManager()->get_component<transform_component>(rightWall.GetObjId());
    right_wall_transform_component->scale = { 1.0f ,0.1f ,5.5f };
    right_wall_transform_component->position = { 220.0f,18.0f,-1100.0f };
    right_wall_transform_component->rotation = { 0.0f,0.0f,-90.0f };
    objInRoom["rightWall"] = rightWall.GetObjId();

    auto right_material = engine.GetComponentManager()->get_component<material_cmp>(rightWall.GetObjId());
    right_material->textures_[0] = wallText;

 
    auto point1 = phong.CreatePointLight({ 0.0f,0.0f ,-8.0f }, Attenuation::Att_325, { 1.0f,0.0f ,0.0f });
    transform_component* pointTransform1 = engine.GetComponentManager()->get_component<transform_component>(point1);
    pointTransform1->parent_id = room;
    objInRoom["point1"] = point1;

    auto point2 = phong.CreatePointLight({ 0.0f,0.0f ,-700.0f }, Attenuation::Att_325, { 1.0f,0.6f ,0.0f });
    transform_component* pointTransform2 = engine.GetComponentManager()->get_component<transform_component>(point1);
    pointTransform2->parent_id = room;
    objInRoom["point2"] = point2;

    auto point3 = phong.CreatePointLight({ 0.0f,0.0f ,-95.0f }, Attenuation::Att_325, { 1.0f,1.0f ,0.0f });
    transform_component* pointTransform3 = engine.GetComponentManager()->get_component<transform_component>(point3);
    pointTransform3->parent_id = room;
    objInRoom["point3"] = point3;

    auto point4 = phong.CreatePointLight({ 0.0f,0.0f ,-161.0f }, Attenuation::Att_325, { 0.29f,1.0f ,0.0f });
    transform_component* pointTransform4 = engine.GetComponentManager()->get_component<transform_component>(point4);
    pointTransform4->parent_id = room;
    objInRoom["point4"] = point4;

    auto point5 = phong.CreatePointLight({ 0.0f,0.0f ,-226.0f }, Attenuation::Att_325, { 0.0f,0.78f ,1.0f });
    transform_component* pointTransform5 = engine.GetComponentManager()->get_component<transform_component>(point5);
    pointTransform5->parent_id = room;
    objInRoom["point5"] = point5;

    auto point6 = phong.CreatePointLight({ 0.0f,0.0f ,-295.0f }, Attenuation::Att_325, { 0.72f,0.0f ,0.72f });
    transform_component* pointTransform6 = engine.GetComponentManager()->get_component<transform_component>(point6);
    pointTransform6->parent_id = room;
    objInRoom["point6"] = point6;




    std::string catString = "../../assets/pointLightScene/cat/cat.obj";
    ObjSystem catL1(catString, engine, "catL1Point", room, KObjectType::child);
    transform_component* transformCatL1 = engine.GetComponentManager()->get_component<transform_component>(catL1.GetObjId());
    objInRoom["catL1"] = catL1.GetObjId();

    transformCatL1->position = { -156.0f,-80.0f,-1060.0f };
    transformCatL1->rotation = { 90.0f,-180.0f,-90.0f };
    transformCatL1->scale = { 1.0f,1.0f,1.0f };


    ObjSystem catR1(catString, engine, "catR1Point", room, KObjectType::child);
    transform_component* transformCatR1 = engine.GetComponentManager()->get_component<transform_component>(catR1.GetObjId());
    objInRoom["catR1"] = catR1.GetObjId();

    transformCatR1->position = { 156.0f,-80.0f,-1060.0f };
    transformCatR1->rotation = { 90.0f,-180.0f,-260.0f };
    transformCatR1->scale = { 1.0f,1.0f,1.0f };


    std::string deathCatString = "../../assets/pointLightScene/deathCat/CatTurn.obj";
    ObjSystem deathcatL1(deathCatString, engine, "deathcatL1Point", room, KObjectType::child);
    transform_component* transforDeathmCatL1 = engine.GetComponentManager()->get_component<transform_component>(deathcatL1.GetObjId());
    objInRoom["deathcatL1"] = deathcatL1.GetObjId();
    objSysInRoom["deathcatL1"] = deathcatL1.GetChildrens();

    transforDeathmCatL1->position = { -156.0f,-80.0f,-1060.0f };
    transforDeathmCatL1->rotation = { 0.0f,-65.0f,0.0f };
    transforDeathmCatL1->scale = { 5.0f,5.0f,5.0f };
    int i = 0;

    for (auto child : deathcatL1.GetChildrens())
    {
        engine.GetComponentManager()->get_component<scene_object_cmp>(child)->active = false;
        std::string name = "deathcatL1" + std::to_string(i);
        objInRoom[name] = child;
        i++;
    }




    ObjSystem deathcatR1(deathCatString, engine, "deathcatR1Point", room, KObjectType::child);
    transform_component* transforDeathmCatR1 = engine.GetComponentManager()->get_component<transform_component>(deathcatR1.GetObjId());
    objInRoom["deathcatR1"] = deathcatR1.GetObjId();
    objSysInRoom["deathcatR1"] = deathcatR1.GetChildrens();


    for (auto child : deathcatR1.GetChildrens())
    {
        engine.GetComponentManager()->get_component<scene_object_cmp>(child)->active = false;
        std::string name = "deathcatR1" + std::to_string(i);
        objInRoom[name] = child;
        i++;
    }
    transforDeathmCatR1->position = { 156.0f,-80.0f,-1060.0f };
    transforDeathmCatR1->rotation = { 0.0f,-130.0f,0.0f };
    transforDeathmCatR1->scale = { 5.0f,5.0f,5.0f };
    engine.GetComponentManager()->get_component<scene_object_cmp>(deathcatR1.GetObjId())->active = false;


    ObjSystem catL2(catString, engine, "catL2Point", room, KObjectType::child);
    transform_component* transformCatL2 = engine.GetComponentManager()->get_component<transform_component>(catL2.GetObjId());
    objInRoom["catL2"] = catL2.GetObjId();

    transformCatL2->position = { -156.0f,-80.0f,-1700.0f };
    transformCatL2->rotation = { 90.0f,-180.0f,-90.0f };
    transformCatL2->scale = { 1.0f,1.0f,1.0f };

    ObjSystem deathcatL2(deathCatString, engine, "deathcatL2Point", room, KObjectType::child);
    transform_component* transforDeathmCatL2 = engine.GetComponentManager()->get_component<transform_component>(deathcatL2.GetObjId());
    objInRoom["deathcatL2"] = deathcatL2.GetObjId();
    objSysInRoom["deathcatL2"] = deathcatL2.GetChildrens();

    transforDeathmCatL2->position = { -156.0f,-80.0f,-1700.0f };
    transforDeathmCatL2->rotation = { 0.0f,-75.0f,0.0f };
    transforDeathmCatL2->scale = { 5.0f,5.0f,5.0f };



    for (auto child : deathcatL2.GetChildrens())
    {
        engine.GetComponentManager()->get_component<scene_object_cmp>(child)->active = false;
        std::string name = "deathcatL2" + std::to_string(i);
        objInRoom[name] = child;
        i++;
    }




    ObjSystem catR2(catString, engine, "catR2Point", room, KObjectType::child);
    transform_component* transformCatR2 = engine.GetComponentManager()->get_component<transform_component>(catR2.GetObjId());
    objInRoom["catR2"] = catR2.GetObjId();

    transformCatR2->position = { 156.0f,-80.0f,-1700.0f };
    transformCatR2->rotation = { 90.0f,-180.0f,90.0f };
    transformCatR2->scale = { 1.0f,1.0f,1.0f };

    ObjSystem deathcatR2(deathCatString, engine, "deathcatR2Point", room, KObjectType::child);
    transform_component* transforDeathmCatR2 = engine.GetComponentManager()->get_component<transform_component>(deathcatR2.GetObjId());
    objInRoom["deathcatR2"] = deathcatR2.GetObjId();
    objSysInRoom["deathcatR2"] = deathcatR2.GetChildrens();

    for (auto child : deathcatR2.GetChildrens())
    {
        engine.GetComponentManager()->get_component<scene_object_cmp>(child)->active = false;
        std::string name = "deathcatR2" + std::to_string(i);
        objInRoom[name] = child;
        i++;
    }
    transforDeathmCatR2->position = { 156.0f,-80.0f,-1700.0f };
    transforDeathmCatR2->rotation = { 0.0f,-115.0f,0.0f };
    transforDeathmCatR2->scale = { 5.0f,5.0f,5.0f };

    std::string pagodaString = "../../assets/pointLightScene/pagoda_pillar/pagoda_pillar.obj";

    std::string wineString = "../../assets/pointLightScene/wine_bottle/wine_bottle.obj";


    std::string fruit_bowlString = "../../assets/pointLightScene/fruit_bowl/fruit_bowl_01.obj";

    std::string appleString = "../../assets/pointLightScene/apple/apple.obj";

    std::string skullString = "../../assets/pointLightScene/skull/skull_no_teeth.obj";



    ObjSystem skullR1(skullString, engine, "skullR1Point", room, KObjectType::child);
    transform_component* transformSkillR1 = engine.GetComponentManager()->get_component<transform_component>(skullR1.GetObjId());
    objInRoom["skullR1"] = skullR1.GetObjId();

    transformSkillR1->position = { 160.0f,28.0f,-1380.0f };
    transformSkillR1->rotation = { 0.0f,-20.0f,0.0f };
    transformSkillR1->scale = { 150.0f,150.0f,150.0f };

    auto skullR1_material = engine.GetComponentManager()->get_component<material_cmp>(skullR1.GetObjId());

    skullR1_material->textures_[0] = concreteText;

    engine.GetComponentManager()->get_component<scene_object_cmp>(skullR1.GetObjId())->active = false;

    ObjSystem skullL1(skullString, engine, "skullL1Point", room, KObjectType::child);
    transform_component* transformSkillL1 = engine.GetComponentManager()->get_component<transform_component>(skullL1.GetObjId());
    objInRoom["skullL1"] = skullL1.GetObjId();

    transformSkillL1->position = { -160.0f,28.0f,-1380.0f };
    transformSkillL1->rotation = { 0.0f,20.0f,0.0f };
    transformSkillL1->scale = { 150.0f,150.0f,150.0f };

    auto skullL1_material = engine.GetComponentManager()->get_component<material_cmp>(skullL1.GetObjId());

    skullL1_material->textures_[0] = concreteText;

    engine.GetComponentManager()->get_component<scene_object_cmp>(skullL1.GetObjId())->active = false;


    ObjSystem pagodaL1(pagodaString, engine, "pagodaL1Point", room, KObjectType::child);
    transform_component* transforpagodaL1 = engine.GetComponentManager()->get_component<transform_component>(pagodaL1.GetObjId());
    objInRoom["pagodaL1"] = pagodaL1.GetObjId();
    transforpagodaL1->position = { -160.0f,-180.0f,-100.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaL1->scale = { 100.0f,100.0f,100.0f };

    auto pagodaL1_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaL1.GetObjId());

    pagodaL1_material->textures_[0] = pagodaText;


    ObjSystem pagodaL2(pagodaString, engine, "pagodaL2Point", room, KObjectType::child);
    transform_component* transforpagodaL2 = engine.GetComponentManager()->get_component<transform_component>(pagodaL2.GetObjId());
    objInRoom["pagodaL2"] = pagodaL2.GetObjId();
    transforpagodaL2->position = { -160.0f,-180.0f,-420.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaL2->scale = { 90.0f,50.0f,90.0f };

    auto pagodaL2_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaL2.GetObjId());

    pagodaL2_material->textures_[0] = pagodaText;


    ObjSystem wineL1(wineString, engine, "wineL1Point", pagodaL2.GetObjId(), KObjectType::child);
    transform_component* transforwineL1 = engine.GetComponentManager()->get_component<transform_component>(wineL1.GetObjId());
    objInRoom["wineL1"] = wineL1.GetObjId();
    transforwineL1->position = { -0.120f,2.0f,0.150f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforwineL1->scale = { 1.5f,2.5f,1.5f };

    auto wine_material = engine.GetComponentManager()->get_component<material_cmp>(wineL1.GetObjId());

    wine_material->textures_[0] = wineText;


    ObjSystem appleL1(appleString, engine, "appleL1Point", pagodaL2.GetObjId(), KObjectType::child);
    transform_component* transforappleL1 = engine.GetComponentManager()->get_component<transform_component>(appleL1.GetObjId());
    objInRoom["appleL1"] = appleL1.GetObjId();
    transforappleL1->position = { 0.05f,2.0f,0.04f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforappleL1->scale = { 1.5f,3.0f,1.5f };

    auto appleL1_material = engine.GetComponentManager()->get_component<material_cmp>(appleL1.GetObjId());
    appleL1_material->textures_[0] = appleText;

    ObjSystem appleL12(appleString, engine, "appleL12Point", pagodaL2.GetObjId(), KObjectType::child);
    transform_component* transforappleL12 = engine.GetComponentManager()->get_component<transform_component>(appleL12.GetObjId());
    objInRoom["appleL12"] = appleL12.GetObjId();
    transforappleL12->position = { 0.06f,2.0f,-0.06f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforappleL12->scale = { 1.5f,3.0f,1.5f };

    auto appleL2_material = engine.GetComponentManager()->get_component<material_cmp>(appleL12.GetObjId());
    appleL2_material->textures_[0] = appleText;

    ObjSystem appleL13(appleString, engine, "appleL13Point", pagodaL2.GetObjId(), KObjectType::child);
    transform_component* transforappleL13 = engine.GetComponentManager()->get_component<transform_component>(appleL13.GetObjId());
    objInRoom["appleL13"] = appleL13.GetObjId();
    transforappleL13->position = { 0.080f,2.20f,-0.02f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforappleL13->scale = { 1.5f,3.0f,1.5f };

    auto appleL3_material = engine.GetComponentManager()->get_component<material_cmp>(appleL13.GetObjId());
    appleL3_material->textures_[0] = appleText;

    ObjSystem appleL14(appleString, engine, "apple1L4Point", pagodaL2.GetObjId(), KObjectType::child);
    transform_component* transforappleL14 = engine.GetComponentManager()->get_component<transform_component>(appleL14.GetObjId());
    objInRoom["appleL14"] = appleL14.GetObjId();
    transforappleL14->position = { 0.160f,2.0f,-0.010f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforappleL14->scale = { 1.5f,3.0f,1.5f };

    auto appleL4_material = engine.GetComponentManager()->get_component<material_cmp>(appleL14.GetObjId());
    appleL4_material->textures_[0] = appleText;

    ObjSystem fruitBowlL1(fruit_bowlString, engine, "fruitBowlL1Point", pagodaL2.GetObjId(), KObjectType::child);
    transform_component* transforfruitBowlL1 = engine.GetComponentManager()->get_component<transform_component>(fruitBowlL1.GetObjId());
    objInRoom["fruitBowlL1"] = fruitBowlL1.GetObjId();
    transforfruitBowlL1->position = { 0.1f,2.0f,0.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforfruitBowlL1->scale = { 1.0f,1.2f,1.0f };

    auto fruitBowlL1_material = engine.GetComponentManager()->get_component<material_cmp>(fruitBowlL1.GetObjId());

    fruitBowlL1_material->textures_[0] = concreteText;


    ObjSystem pagodaL3(pagodaString, engine, "pagodaL3Point", room, KObjectType::child);
    transform_component* transforpagodaL3 = engine.GetComponentManager()->get_component<transform_component>(pagodaL3.GetObjId());
    objInRoom["pagodaL3"] = pagodaL3.GetObjId();
    transforpagodaL3->position = { -160.0f,-180.0f,-740.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaL3->scale = { 100.0f,100.0f,100.0f };

    auto pagodaL3_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaL3.GetObjId());

    pagodaL3_material->textures_[0] = pagodaText;


    ObjSystem pagodaL4(pagodaString, engine, "pagodaL4Point", room, KObjectType::child);
    transform_component* transforpagodaL4 = engine.GetComponentManager()->get_component<transform_component>(pagodaL4.GetObjId());
    objInRoom["pagodaL4"] = pagodaL4.GetObjId();
    transforpagodaL4->position = { -160.0f,-180.0f,-1060.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaL4->scale = { 90.0f,50.0f,90.0f };

    auto pagodaL4_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaL4.GetObjId());

    pagodaL4_material->textures_[0] = pagodaText;


    ObjSystem pagodaL5(pagodaString, engine, "pagodaL5Point", room, KObjectType::child);
    transform_component* transforpagodaL5 = engine.GetComponentManager()->get_component<transform_component>(pagodaL5.GetObjId());
    objInRoom["pagodaL5"] = pagodaL5.GetObjId();
    transforpagodaL5->position = { -160.0f,-180.0f,-1380.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaL5->scale = { 100.0f,100.0f,100.0f };

    auto pagodaL5_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaL5.GetObjId());

    pagodaL5_material->textures_[0] = pagodaText;

    ObjSystem pagodaL6(pagodaString, engine, "pagodaL6Point", room, KObjectType::child);
    transform_component* transforpagodaL6 = engine.GetComponentManager()->get_component<transform_component>(pagodaL6.GetObjId());
    objInRoom["pagodaL6"] = pagodaL6.GetObjId();
    transforpagodaL6->position = { -160.0f,-180.0f,-1700.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaL6->scale = { 90.0f,50.0f,90.0f };

    auto pagodaL6_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaL6.GetObjId());

    pagodaL6_material->textures_[0] = pagodaText;


    ObjSystem pagodaR1(pagodaString, engine, "pagodaR1Point", room, KObjectType::child);
    transform_component* transforpagodaR1 = engine.GetComponentManager()->get_component<transform_component>(pagodaR1.GetObjId());
    objInRoom["pagodaR1"] = pagodaR1.GetObjId();
    transforpagodaR1->position = { 160.0f,-180.0f,-100.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaR1->scale = { 100.0f,100.0f,100.0f };

    auto pagodaR1_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaR1.GetObjId());

    pagodaR1_material->textures_[0] = pagodaText;

    ObjSystem pagodaR2(pagodaString, engine, "pagodaR2Point", room, KObjectType::child);
    transform_component* transforpagodaR2 = engine.GetComponentManager()->get_component<transform_component>(pagodaR2.GetObjId());
    objInRoom["pagodaR2"] = pagodaR2.GetObjId();
    transforpagodaR2->position = { 160.0f,-180.0f,-420.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaR2->scale = { 90.0f,50.0f,90.0f };

    auto pagodaR2_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaR2.GetObjId());

    pagodaR2_material->textures_[0] = pagodaText;

    ObjSystem wineR1(wineString, engine, "wineR1Point", pagodaR2.GetObjId(), KObjectType::child);
    transform_component* transforwineR1 = engine.GetComponentManager()->get_component<transform_component>(wineR1.GetObjId());
    objInRoom["wineR1"] = wineR1.GetObjId();
    transforwineR1->position = { 0.120f,2.0f,0.150f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforwineR1->scale = { 1.5f,2.5f,1.5f };

    auto wineR1_material = engine.GetComponentManager()->get_component<material_cmp>(wineR1.GetObjId());

    wineR1_material->textures_[0] = wineText;

    ObjSystem appleR1(appleString, engine, "appleR1Point", pagodaR2.GetObjId(), KObjectType::child);
    transform_component* transforappleR1 = engine.GetComponentManager()->get_component<transform_component>(appleR1.GetObjId());
    objInRoom["appleR1"] = appleR1.GetObjId();
    transforappleR1->position = { -0.05f,2.0f,0.04f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforappleR1->scale = { 1.5f,3.0f,1.5f };

    auto appleR1_material = engine.GetComponentManager()->get_component<material_cmp>(appleR1.GetObjId());
    appleR1_material->textures_[0] = appleText;

    ObjSystem appleR12(appleString, engine, "appleR12Point", pagodaR2.GetObjId(), KObjectType::child);
    transform_component* transforappleR12 = engine.GetComponentManager()->get_component<transform_component>(appleR12.GetObjId());
    objInRoom["appleR12"] = appleR12.GetObjId();
    transforappleR12->position = { -0.06f,2.0f,-0.06f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforappleR12->scale = { 1.5f,3.0f,1.5f };

    auto appleR2_material = engine.GetComponentManager()->get_component<material_cmp>(appleR12.GetObjId());
    appleR2_material->textures_[0] = appleText;

    ObjSystem appleR13(appleString, engine, "appleR13Point", pagodaR2.GetObjId(), KObjectType::child);
    transform_component* transforappleR13 = engine.GetComponentManager()->get_component<transform_component>(appleR13.GetObjId());
    objInRoom["appleR13"] = appleR13.GetObjId();
    transforappleR13->position = { -0.080f,2.20f,-0.02f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforappleR13->scale = { 1.5f,3.0f,1.5f };

    auto appleR3_material = engine.GetComponentManager()->get_component<material_cmp>(appleR13.GetObjId());
    appleR3_material->textures_[0] = appleText;

    ObjSystem appleR14(appleString, engine, "apple1L4Point", pagodaR2.GetObjId(), KObjectType::child);
    transform_component* transforappleR14 = engine.GetComponentManager()->get_component<transform_component>(appleR14.GetObjId());
    objInRoom["appleR14"] = appleR14.GetObjId();
    transforappleR14->position = { -0.160f,2.0f,-0.010f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforappleR14->scale = { 1.5f,3.0f,1.5f };

    auto appleR4_material = engine.GetComponentManager()->get_component<material_cmp>(appleR14.GetObjId());
    appleR4_material->textures_[0] = appleText;

    ObjSystem fruitBowlR1(fruit_bowlString, engine, "fruitBowlR1Point", pagodaR2.GetObjId(), KObjectType::child);
    transform_component* transforfruitBowlR1 = engine.GetComponentManager()->get_component<transform_component>(fruitBowlR1.GetObjId());
    objInRoom["fruitBowlR1"] = fruitBowlR1.GetObjId();
    transforfruitBowlR1->position = { -0.1f,2.0f,0.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforfruitBowlR1->scale = { 1.0f,1.2f,1.0f };

    auto fruitBowlR1_material = engine.GetComponentManager()->get_component<material_cmp>(fruitBowlR1.GetObjId());

    fruitBowlR1_material->textures_[0] = concreteText;

    ObjSystem pagodaR3(pagodaString, engine, "pagodaR3Point", room, KObjectType::child);
    transform_component* transforpagodaR3 = engine.GetComponentManager()->get_component<transform_component>(pagodaR3.GetObjId());
    objInRoom["pagodaR3"] = pagodaR3.GetObjId();
    transforpagodaR3->position = { 160.0f,-180.0f,-740.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaR3->scale = { 100.0f,100.0f,100.0f };

    auto pagodaR3_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaR3.GetObjId());

    pagodaR3_material->textures_[0] = pagodaText;

    ObjSystem pagodaR4(pagodaString, engine, "pagodaR4Point", room, KObjectType::child);
    transform_component* transforpagodaR4 = engine.GetComponentManager()->get_component<transform_component>(pagodaR4.GetObjId());
    objInRoom["pagodaR4"] = pagodaR4.GetObjId();
    transforpagodaR4->position = { 160.0f,-180.0f,-1060.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaR4->scale = { 90.0f,50.0f,90.0f };
    auto pagodaR4_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaR4.GetObjId());

    pagodaR4_material->textures_[0] = pagodaText;

    ObjSystem pagodaR5(pagodaString, engine, "pagodaR5Point", room, KObjectType::child);
    transform_component* transforpagodaR5 = engine.GetComponentManager()->get_component<transform_component>(pagodaR5.GetObjId());
    objInRoom["pagodaR5"] = pagodaR5.GetObjId();
    transforpagodaR5->position = { 160.0f,-180.0f,-1380.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaR5->scale = { 100.0f,100.0f,100.0f };

    auto pagodaR5_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaR5.GetObjId());

    pagodaR5_material->textures_[0] = pagodaText;

    ObjSystem pagodaR6(pagodaString, engine, "pagodaR6Point", room, KObjectType::child);
    transform_component* transforpagodaR6 = engine.GetComponentManager()->get_component<transform_component>(pagodaR6.GetObjId());
    objInRoom["pagodaR6"] = pagodaR6.GetObjId();
    transforpagodaR6->position = { 160.0f,-180.0f,-1700.0f };
    //transformCat1->rotation = { 0.0f,90.0f,0.0f };
    transforpagodaR6->scale = { 90.0f,50.0f,90.0f };


    auto pagodaR6_material = engine.GetComponentManager()->get_component<material_cmp>(pagodaR6.GetObjId());
    pagodaR6_material->textures_[0] = pagodaText;
    music_ = buffer_.AddAudio("../../assets/Audio/thriller.ogg");

    isActivated = false;

}
void Room::RenderPointRoom(Engine& engine, size_t cameraId, RoomTV& tvRoom, size_t ambientEntity) {

    if (isActivated) {
        transform_component* transformCamera = engine.GetComponentManager()->get_component<transform_component>(cameraId);
        transform_component* transformPilar = engine.GetComponentManager()->get_component<transform_component>(objInRoom["pagodaL3"]);
        light_cmp* point1 = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point1"]);
        light_cmp* point2 = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point2"]);
        light_cmp* point3 = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point3"]);
        light_cmp* point4 = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point4"]);
        light_cmp* point5 = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point5"]);
        light_cmp* point6 = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point6"]);

        transform_component* door_position = engine.GetComponentManager()->get_component<transform_component>(objInRoom["doorWallPoint"]);

        camera_component* cameraComp = engine.GetComponentManager()->get_component<camera_component>(cameraId);


        if ((transformCamera->worldposition.z <= -1050.0f) && isNotInDoor) {
            door_position->position.y-= 2;
            //counterInPoint += static_cast<float>(engine.GetMainWindow()->GetDeltaTime());
            cameraComp->speed = 0.0f;
            tvRoom.isActivated = true;
            cameraComp->farPlane = 3000.0f;

        }

        if (door_position->position.y <= -380.0f) {
            isNotInDoor = false;
            cameraComp->speed = 3.0f;

            tvRoom.isActivated = true;
            for (auto lights : tvRoom.lightsInRoom)
            {
                engine.GetComponentManager()->get_component<light_cmp>(lights)->active = true;
            }
        }

        if (transformCamera->position.z <= -1075.0f) {

            StopMusic(engine);
            DeleteRoom(engine);
            isActivated = false;
            engine.GetComponentManager()->get_component<light_cmp>(ambientEntity)->specular_strength = 0.2f;
            tvRoom.PlayMusic(engine);
            //transformCamera->position = {0.0f,-40.0f,-1150.00f};

            return;
        }

        if (transformCamera->position.z <= transformPilar->position.z) {

            if (transformCamera->position.z <= transformPilar->position.z && counter <= 8) {
                cameraComp->speed = 0;
            }

            if (counter >= 2) {
                point6->active = false;
            }
            if (counter >= 3) {
                point5->active = false;
            }
            if (counter >= 4) {
                point4->active = false;
            }
            if (counter >= 5) {
                point1->active = false;
                point2->active = false;
                point3->active = false;
                engine.GetComponentManager()->get_component<scene_object_cmp>(objInRoom["catL1"])->active = false;
                engine.GetComponentManager()->get_component<scene_object_cmp>(objInRoom["catR1"])->active = false;
                engine.GetComponentManager()->get_component<scene_object_cmp>(objInRoom["skullR1"])->active = true;
                engine.GetComponentManager()->get_component<scene_object_cmp>(objInRoom["skullL1"])->active = true;
                engine.GetComponentManager()->get_component<scene_object_cmp>(objInRoom["catL2"])->active = false;
                engine.GetComponentManager()->get_component<scene_object_cmp>(objInRoom["catR2"])->active = false;
                for (auto child : objSysInRoom["deathcatL1"])
                {
                    engine.GetComponentManager()->get_component<scene_object_cmp>(child)->active = true;
                }

                for (auto child : objSysInRoom["deathcatL2"])
                {
                    engine.GetComponentManager()->get_component<scene_object_cmp>(child)->active = true;
                }

                for (auto child : objSysInRoom["deathcatR1"])
                {
                    engine.GetComponentManager()->get_component<scene_object_cmp>(child)->active = true;
                }

                for (auto child : objSysInRoom["deathcatR2"])
                {
                    engine.GetComponentManager()->get_component<scene_object_cmp>(child)->active = true;
                }
            }

            if (counter >= 7) {
                point3->color = { 1.0f, 0.0f, 0.0f };
                point3->active = true;
                point3->attenuation = Attenuation::Att_325;
            }
            if (counter >= 7.5) {
                point4->color = { 1.0f, 0.0f, 0.0f };
                point4->active = true;
                point4->attenuation = Attenuation::Att_325;

            }
            if (counter >= 8.0) {
                point5->color = { 1.0f, 0.0f, 0.0f };
                point5->active = true;
                point5->attenuation = Attenuation::Att_325;

            }
            if (counter >= 8.5 && (transformCamera->worldposition.z > -1050.0f)) {
                point6->color = { 1.0f, 0.0f, 0.0f };
                point6->active = true;
                point6->attenuation = Attenuation::Att_325;
                cameraComp->speed = 0.5f;

            }

            counter += static_cast<float>(engine.GetMainWindow()->GetDeltaTime());
        }
    }    
}
void Room::RenderDirectionalRoom(Engine& engine, size_t cameraId, Room& spotRoom) {

    if (isActivated) {
        transform_component* tmp_second_position = engine.GetComponentManager()->get_component<transform_component>(cameraId);
        camera_component* camera = engine.GetComponentManager()->get_component<camera_component>(cameraId);
        transform_component* door_position = engine.GetComponentManager()->get_component<transform_component>(objInRoom["doorWallDirectional"]);

        if ((tmp_second_position->worldposition.z <= -160.0f) && isNotInDoor) {
            door_position->position.y--;
            counter += static_cast<float>(engine.GetMainWindow()->GetDeltaTime());        
            engine.GetComponentManager()->get_component<light_cmp>(objInRoom["directional"])->active = false;
            engine.GetComponentManager()->get_component<light_cmp>(objInRoom["directional"])->active_shadows = false;
            camera->speed = 0.0f;
        }


        if (door_position->position.y <= -380.0f) {
            isNotInDoor = false;
            camera->speed = 0.5f;
            isNotInDoor = false;
        }

        if (counter >= 6.0f) {
        }

        if (tmp_second_position->worldposition.z <= -200.0f) {
            spotRoom.PlayMusic(engine);
            DeleteRoom(engine);
            spotRoom.isActivated = true;
        }
    }

}
void Room::RenderSpotRoom(Engine& engine, size_t cameraId, Room &pointRoom) {

    if (isActivated) {
        auto spot1Light = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["spot1"]);
        auto point1Light = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point1"]);
        auto spot2Light = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["spot2"]);
        auto point2Light = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point2"]);
        auto spot3Light = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["spot3"]);
        auto point3Light = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point3"]);
        auto spot4Light = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["spot4"]);
        auto point4Light = engine.GetComponentManager()->get_component<light_cmp>(objInRoom["point4"]);
        auto spot1LightTransfrom = engine.GetComponentManager()->get_component<transform_component>(objInRoom["spot1"]);
        auto spot2LightTransfrom = engine.GetComponentManager()->get_component<transform_component>(objInRoom["spot2"]);




        transform_component* door_position = engine.GetComponentManager()->get_component<transform_component>(objInRoom["doorWallSpot"]);

        transform_component* tmp_second_position = engine.GetComponentManager()->get_component<transform_component>(cameraId);
        camera_component* camera = engine.GetComponentManager()->get_component<camera_component>(cameraId);


        if ((tmp_second_position->worldposition.z <= -600.0f) && isNotInDoor) {
            door_position->position.y-= 2;
            counter += static_cast<float>(engine.GetMainWindow()->GetDeltaTime());

            engine.GetComponentManager()->get_component<transform_component>(pointRoom.objInRoom["roof"])->scale = { 5.50f,0.1f,5.50f };
            engine.GetComponentManager()->get_component<transform_component>(pointRoom.objInRoom["roof"])->rotation = { 0.0f,0.0f,0.0f };

            //engine.GetComponentManager()->get_component<transform_component>(pointRoom.objInRoom["floor"])->scale = { 5.50f,0.1f,5.50f };
            //engine.GetComponentManager()->get_component<transform_component>(pointRoom.objInRoom["floor"])->rotation = { 0.0f,0.0f,0.0f };

            engine.GetComponentManager()->get_component<transform_component>(pointRoom.objInRoom["rightWall"])->scale = { 5.50f,0.1f,5.50f };
            engine.GetComponentManager()->get_component<transform_component>(pointRoom.objInRoom["rightWall"])->rotation = { -90.0f,0.0f,-90.0f };


            engine.GetComponentManager()->get_component<transform_component>(pointRoom.objInRoom["leftWall"])->scale = { 5.50f,0.1f,5.50f };
            engine.GetComponentManager()->get_component<transform_component>(pointRoom.objInRoom["leftWall"])->rotation = { -90.0f,0.0f,90.0f };
            camera->speed = 0.0f;
        }


        if (door_position->position.y <= -380.0f) {
            isNotInDoor = false;
            camera->speed = 0.5f;
        }

        if (tmp_second_position->position.z <= -650.0f) {
            pointRoom.isActivated = true;
            
            StopMusic(engine);
            isActivated = false;
            pointRoom.PlayMusic(engine);
            DeleteRoom(engine);
        }

        spot1Light->active = true;
        point1Light->active = true;

        if (tmp_second_position->position.z <= spot1LightTransfrom->worldposition.z) {
            spot2Light->active = true;
            spot3Light->active = true;
            point2Light->active = true;
            point3Light->active = true;
            if (tmp_second_position->position.z <= spot2LightTransfrom->worldposition.z) {
                spot4Light->active = true;
                point4Light->active = true;
            }
        }
    }
   



}
void Room::RenderFinalRoom(Engine& engine, size_t cameraId, RenderBase& render) {

    if (isActivated) {

        transform_component* tmp_second_position = engine.GetComponentManager()->get_component<transform_component>(objInRoom["mainPlanet"]);

        tmp_second_position->rotation.y += (static_cast<float>(engine.GetMainWindow()->GetDeltaTime()) * 10.0f);


        transform_component* transformPlanet2 = engine.GetComponentManager()->get_component<transform_component>(objInRoom["planet2"]);

        transformPlanet2->rotation.y += (static_cast<float>(engine.GetMainWindow()->GetDeltaTime()) * 30.0f);

        transform_component* transformPlanet3 = engine.GetComponentManager()->get_component<transform_component>(objInRoom["planet3"]);
        transform_component* transformmoonPlanet3 = engine.GetComponentManager()->get_component<transform_component>(objInRoom["moonPlanet3"]);
        transform_component* transformmoon2Planet3 = engine.GetComponentManager()->get_component<transform_component>(objInRoom["moon2Planet3"]);

        transformPlanet3->rotation.y += (static_cast<float>(engine.GetMainWindow()->GetDeltaTime()) * 50.0f);
        transformPlanet3->rotation.x += (static_cast<float>(engine.GetMainWindow()->GetDeltaTime()) * 50.0f);
    
        transformmoonPlanet3->rotation.y += (static_cast<float>(engine.GetMainWindow()->GetDeltaTime()) * 20.0f);
        transformmoon2Planet3->rotation.y += (static_cast<float>(engine.GetMainWindow()->GetDeltaTime()) * 20.0f);


        auto sun_material = engine.GetComponentManager()->get_component<material_cmp>(objInRoom["mainPlanet"]);
        sun_material->comp[0].float_value = static_cast<float>(glfwGetTime());

        auto planet2_material = engine.GetComponentManager()->get_component<material_cmp>(objInRoom["planet2"]);
        planet2_material->comp[0].float_value = static_cast<float>(glfwGetTime());

        auto planet3_material = engine.GetComponentManager()->get_component<material_cmp>(objInRoom["planet3"]);
        planet3_material->comp[0].float_value = static_cast<float>(glfwGetTime());

        auto planet4_material = engine.GetComponentManager()->get_component<material_cmp>(objInRoom["planet4"]);
        planet4_material->comp[0].float_value = static_cast<float>(glfwGetTime());



        if (counter >= 2) {

            if (postProcessKernelActivated) {

                render.GetPostProcess("kernel")->SetActive(true);
            }
            else {
                render.GetPostProcess("Negative")->SetActive(true);
            }

        }

        if (counter>= 4) {
            if (postProcessKernelActivated) {

                render.GetPostProcess("kernel")->SetActive(false);
                postProcessKernelActivated = false;
            }
            else {
                render.GetPostProcess("Negative")->SetActive(false);
                postProcessKernelActivated = true;

            }
                counter = 0;

        }

        counter += static_cast<float>(engine.GetMainWindow()->GetDeltaTime());

    
    }
}

Room::~Room()
{
    
}

size_t Room::GetId()
{
    return id_room;
}
