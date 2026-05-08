#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"
#include "Renderer/program.h"
#include "Renderer/mesh.hpp"
#include "Renderer/render.hpp"


int main(int,char**) {
    Engine engine;
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    auto w = Window::make(&engine,2040,1024,"Program Test");
    auto& window = w.value();
   
    if(engine.is_init)
    {
        KM_DEBUG("KM_Graphics v{}.{}", 0, 1)
    }

   
    auto program_opt = Program::make("../../examples/PruebasFragments/prueba.shader");

    auto program_opt2 = Program::make("../../examples/PruebasFragments/pruebafragment.frag","../../examples/PruebasFragments/pruebavertex.vert");

    if (!program_opt.has_value()) {

        KM_ERROR("Program dont created")

    }

    Mesh myObj_2("../../assets/12221_Cat_v1_l3.obj", 0.01f);

    float position[3] = { 0,0,0 };
    program_opt->use();

    while (!window.is_done()) {
        window.Update();
       

        double  timeValue = glfwGetTime();
        float rgb[3] = { 0.0f,static_cast<float>(sin(timeValue) / 2.0 + 0.5) ,0.0f };

        float other[3] = { 0.0001f,0.0001f,0.0001f };
        position[0] += other[0];
        position[1] += other[1];
        position[2] += other[2];
        int vertexColorLocation = program_opt->get_uniform_location("aColor");
        int pos = program_opt->get_uniform_location("position");

        program_opt->set_uniform_value(pos, T_FLOAT_3, position);
        program_opt->set_uniform_value(vertexColorLocation, T_FLOAT_3, rgb);
        myObj_2.draw();

    	ImGui::ShowDemoWindow();
        window.Render();
        
    }


    return 0;
}
