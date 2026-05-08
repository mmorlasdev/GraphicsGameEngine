#include "Systems/rendersystem.h"

#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"


#include "Components/render_cmp.hpp"
#include "Components/texture_cmp.hpp"

#include "Systems/phongsystem.h"
#include "Systems/transform_sys.h"
#include "Systems/camera_sys.h"
#include <imgui.h>

int main(int, char**) {
    Engine engine;
    KM_DEBUG("KM_Graphics v{}.{}", 0, 1)

    PhongSystem phong(&engine);
    phong.CreateAmbientLight();
    phong.CreateDirectionalLight();
   // phong.CreatePointLight(glm::vec3(0.0f), Attenuation::Att_325);
    //phong.CreateSpotLight(glm::vec3(0.0f),Attenuation::Att_325);


    CameraSystem camera_system(&engine);
    camera_system.CreateCamera();


    transform_component tmp_transform_cmp;
    tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
    tmp_transform_cmp.scale = { 0.1f,0.1f ,0.1f };
    tmp_transform_cmp.rotation = { 0.0f,0.0f ,0.0f };

    Mesh myObj("../../assets/sponza.obj", 1.0f);
    //ComplexMesh myObj(&engine,"../../assets/sponza.obj", 1.0f);
    texture_cmp myText("../../assets/Cat_diffuse.jpg");
    ////Mesh myObj("../../assets/sponza.obj", 1.0f);
    render_component tmp_render_cmp;
    std::shared_ptr<STmeshData> mes = std::make_shared<STmeshData>(*myObj.obj_data_);
    tmp_render_cmp.meshdata = mes;
    ////   
    auto entity = engine.get_component_manager()->new_entity(true, "sponza");
    engine.get_component_manager()->set_component<transform_component>(entity, tmp_transform_cmp);
    engine.get_component_manager()->set_component<texture_cmp>(entity, myText);
    engine.get_component_manager()->set_component<render_component>(entity, tmp_render_cmp);

    Mesh myObj2("../../assets/cube.obj", 1.0f);
    render_component tmp_render_cmp2;
    std::shared_ptr<STmeshData> mes2 = std::make_shared<STmeshData>(*myObj2.obj_data_);

    tmp_render_cmp2.meshdata = mes2;
    auto entity2 = engine.get_component_manager()->new_entity(true, "suzanne");
    engine.get_component_manager()->set_component<transform_component>(entity2, tmp_transform_cmp);
    engine.get_component_manager()->set_component<render_component>(entity2, tmp_render_cmp2);

    //phong.CreatePointLight(glm::vec3(0.0f), Attenuation::Att_325);
    //std::shared_ptr<STmeshData> myMesh = myObj.obj_data_;
    RenderSystem render(engine);

    //program_opt->use();

    while (!engine.isDone()) {
        engine.get_main_window()->Update();

        TransformSystem(&engine);
        camera_system.UpdateCameraPosition();

        camera_system.UpdateCamera();
        render.RenderScene();        
        engine.get_main_window()->Render();

    }
    return 0;
}
