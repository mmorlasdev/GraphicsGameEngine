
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
   // phong.CreateSpotLight();
    CameraSystem camera_system(&engine);
    // First camera
    size_t first = camera_system.CreateCamera();
    size_t second = camera_system.CreateCamera();
    engine.ActiveGameScene(second);
    Basic_Source::InitBasicSources();
    
    std::string gatoString = "../../assets/cat/cat.obj";
    ObjSystem catInput(gatoString, engine, "Cat");
    transform_component* catTransform = engine.GetComponentManager()->get_component<transform_component>(catInput.GetObjId());
    catTransform->rotation.x = -180.0f;
    catTransform->position = { 0.0f,-100.0f,-157.0f };

    std::string cubeString = "../../assets/test_uvcube.fbx";
    ObjSystem autoCube(cubeString, engine, "cube");
    transform_component* tmpTransformPlatform = engine.GetComponentManager()->get_component<transform_component>(autoCube.GetObjId());
    tmpTransformPlatform->scale = { 1.0f ,0.1f ,1.0f };
    tmpTransformPlatform->position = { 0.0f,-200.0f,0.0f };

    std::string a = "../../assets/suzanne.obj";
    ObjSystem s(a, engine, "Suzzane");
    transform_component* tmpTransformsuzzane = engine.GetComponentManager()->get_component<transform_component>(s.GetObjId());

    tmpTransformsuzzane->position = { 88.0f,-100.0f,-137.0f };
    tmpTransformsuzzane->rotation = { 193.0f,0.0f,0.0f };
    tmpTransformsuzzane->scale = { 50.0f,50.0f,50.0f };

   auto material = engine.GetComponentManager()->get_component<material_cmp>(autoCube.GetObjId());

  // RenderDeferred render(engine);

    RenderSystem render(engine);

    while (!engine.isDone()) {
        engine.GetMainWindow()->Update();

        TransformSystem(&engine);
        camera_system.UpdateCamera();
        camera_system.UpdateCameraPosition();

        render.RenderScene();
       render.RenderScene(engine.getGameBuffer(),second);
        
        engine.GetMainWindow()->Render();

    }
    return 0;
}
