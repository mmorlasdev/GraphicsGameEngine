
#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"
#include "Renderer/texture.hpp"
#include "Core/basic_sources.hpp"
#include "Systems/camera_sys.h"
#include "Systems/obj_sys.h"
#include "Systems/phongsystem.h"
#include "Systems/transform_sys.h"
#include "Systems/Render/render_deferred.h"
#include "Systems/Render/render_forward.h"


int main(int, char**) {
    Engine engine;

    KM_DEBUG("KM_Graphics v{}.{}", 0, 1)

    PhongSystem phong(&engine);
   // phong.CreateAmbientLight();
    phong.CreateDirectionalLight();
    //phong.CreatePointLight();
    phong.CreateSpotLight(glm::vec3(0.0f), Attenuation::Att_3250, glm::vec3(0.0f, 0.0f, -1.0f));

    CameraSystem camera_system(&engine);
    size_t first = camera_system.CreateCamera();


    Basic_Source::InitBasicSources();


    std::string gatoString = "../../assets/cat/cat.obj";
    ObjSystem catInput(gatoString, engine, "Cat");
    transform_component* tmpTransform = engine.GetComponentManager()->get_component<transform_component>(catInput.GetObjId());
    tmpTransform->rotation.x = -180.0f;
    tmpTransform->position = { 0.0f,5.0f,-150.0f };

    //std::string Drake = "../../assets/dragon.obj";
    //ObjSystem drakeobj(Drake, engine, "Drake");
    //transform_component* tmpTransformAutoCube = engine.GetComponentManager()->get_component<transform_component>(drakeobj.GetObjId());
    //tmpTransformAutoCube->position = { -104.0f,50.0f,-136.0f };
    //tmpTransformAutoCube->scale = { 50.0f,50.0f,50.0f };


    std::string cubeString = "../../assets/test_uvcube.fbx";
    ObjSystem autoCube(cubeString, engine, "cube");
    transform_component* tmpTransformAutoDrake = engine.GetComponentManager()->get_component<transform_component>(autoCube.GetObjId());
    tmpTransformAutoDrake->scale = { 1.0f ,0.1f ,1.0f };
    tmpTransformAutoDrake->position = { 0.0f ,0.0f ,-335.0f };
    tmpTransformAutoDrake->rotation.x = 90.0f;

    //std::string a = "../../assets/suzanne.obj";
    //ObjSystem s(a, engine, "Suzzane");
    //transform_component* tmpTransformsuzzane = engine.GetComponentManager()->get_component<transform_component>(s.GetObjId());
    //tmpTransformsuzzane->position = { 88.0f,81.0f,-137.0f };

    //tmpTransformsuzzane->rotation = { 193.0f,0.0f,0.0f };
    //// tmpTransformsuzzane->parent_id = autoCube.GetObjId();
    //tmpTransformsuzzane->scale = { 50.0f,50.0f,50.0f };

    RenderSystem render(engine);

    std::shared_ptr<FrameBuffer> frame_buffer = std::make_shared<FrameBuffer>();



    while (!engine.isDone()) {
        engine.GetMainWindow()->Update();

        TransformSystem(&engine);
        camera_system.UpdateCamera();
        camera_system.UpdateCameraPosition();
        render.RenderScene();

        engine.GetMainWindow()->Render();

    }
    return 0;
}
