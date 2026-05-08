#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Renderer/mesh.hpp"
#include "Core/entities.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"
#include "Core/threads.hpp"
#include "Components/render_cmp.hpp"


void draw(component_list_iterator<render_component> iterator ) {
    
    int counter = 0;

    for (auto it = iterator.begin(); it != iterator.last(); ++it) {

        counter++;
        glDrawArrays(GL_TRIANGLES, 0, (*it).meshdata->size_);

    }
}
int main(int, char**) {
    Engine engine;
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    auto w = Window::make(&engine, 1024, 720, "Render Component Test");
    auto& window = w.value();
   
    JobsSystem j;
    if (engine.is_init)
    {
        KM_DEBUG("KM_Graphics v{}.{}", 0,1)
    }

    
    std::string modelPath = "../../assets/BaseModels.obj";
   
    Mesh myObj_(modelPath, 0.01f,&j);
    Mesh myObj_2("../../assets/suzanne.obj", 0.10f);
 
    for (int i = 0; i < 1000; i++)
    {
        render_component tmp_render_cmp;
        tmp_render_cmp.meshdata = myObj_.obj_data_;
        auto entity = engine.get_component_manager()->new_entity();
        KM_INFO("Making new Entity {}",i)
        engine.get_component_manager()->set_component<render_component>(entity, tmp_render_cmp);
    }
   
    auto iterator = engine.get_component_manager()->get_iterator<render_component>();
    
    srand((unsigned int)time(NULL));
    while (!window.is_done()) {

        window.Update();
        draw(iterator);
        
        window.Render();
    }

    return 0;
}

