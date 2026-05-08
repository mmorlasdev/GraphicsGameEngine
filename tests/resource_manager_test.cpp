

#include <conio.h>

#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"
#include "Core/resource_manager.hpp"

#include "Renderer/mesh.hpp"
#include "Renderer/program.h"
#include "Components/render_cmp.hpp"

int main(int, char**) {
    Engine engine;

    auto w = Window::make(&engine, 1024, 720, "hola");
    auto& window = w.value();
    ResourceManager res("../../assets/");
  
     res.add_loader<Mesh>("obj", [](std::string s) { return Mesh(s); });
     auto prueba = res.load<Mesh>("12221_Cat_v1_l3.obj").get();
     auto prueba2 = res.load<Mesh>("12221_Cat_v1_l3.obj").get();


    if (engine.is_init)
    {
        KM_DEBUG("KM_Graphics v{}.{}", 0,1)
    }
    auto iterator = engine.get_component_manager()->get_iterator<render_component>();

    while (!window.is_done()) {

        window.Update();
        glDrawArrays(GL_TRIANGLES, 0, prueba2->obj_data_->size_);
        window.Render();
    }



    return 0;
}

