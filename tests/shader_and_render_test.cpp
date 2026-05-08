#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"
#include "Renderer/program.h"
#include "Renderer/mesh.hpp"
#include "Components/render_cmp.hpp"
#include "Components/transform_cmp.hpp"
#include "Renderer/camera.hpp"
#include <glm/gtc/matrix_transform.hpp>

void draw(component_list_iterator<render_component> iterator) {

    int counter = 0;
    float other[3] = { 0.000001f,0.000001f,0.000001f};
    auto it = iterator.begin();

    for (auto it = iterator.begin(); it != iterator.last(); ++it) {
        glDrawArrays(GL_TRIANGLES, 0, (*it).meshdata->size_);
    }
}

void transformSystem(component_list_iterator<transform_component> iterator,  Program* program_opt, glm::mat4 modelParent, glm::mat4 projectionParent,glm::mat4 view, float deltaTime) {

    auto it = iterator.begin();


    for (auto it = iterator.begin(); it != iterator.last(); ++it) {

        double  timeValue = glfwGetTime();
        float rgb[3] = { 0.0f,static_cast<float>(sin(timeValue) / 2.0 + 0.5) ,0.0f };
        int vertexColorLocation = program_opt->get_uniform_location("aColor");
        int viewLocation = program_opt->get_uniform_location("view");
        int modelLocation = program_opt->get_uniform_location("model");
        int proyectionLocation = program_opt->get_uniform_location("projection");
        int pos = program_opt->get_uniform_location("position");
        (*it).modelParent = modelParent;

        (*it).modelParent = glm::translate((*it).modelParent, glm::vec3(0.0f, 0.0f, -10.0f));
        (*it).modelParent = glm::scale((*it).modelParent, glm::vec3(1.0f, 1.0f, 1.0f));
        (*it).modelParent = glm::rotate((*it).modelParent, 1.0f * deltaTime, glm::vec3(0.0f, 1.0f, 0.0f));
        (*it).modelParent = glm::rotate((*it).modelParent, 5.0f * deltaTime, glm::vec3(1.0f, 0.0f, 0.0f));
        (*it).modelParent = glm::rotate((*it).modelParent, 5.0f * deltaTime, glm::vec3(0.0f, 0.0f, 1.0f));

       // (*it).projectionParent = projectionParent;

        program_opt->set_uniform_value(vertexColorLocation, T_FLOAT_3, rgb);
        program_opt->set_uniform_value(viewLocation, T_MAT_4x4, &view[0][0]);
        program_opt->set_uniform_value(modelLocation, T_MAT_4x4, &(*it).modelParent[0][0]);
       // program_opt->set_uniform_value(proyectionLocation, T_MAT_4x4, &(*it).projectionParent[0][0]);
    }
}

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


    if (!program_opt.has_value()) {

        KM_ERROR("Program dont created")

    }

    Mesh myObj("../../assets/suzanne.obj", 0.01f);

    for (int i = 0; i < 2; i++)
    {
        render_component tmp_render_cmp;
        transform_component tmp_transform_cmp;
        tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
        tmp_transform_cmp.scale = {2.0f,2.0f ,2.0f };
        tmp_render_cmp.meshdata = myObj.obj_data_;
        auto entity = engine.get_component_manager()->new_entity();
        KM_INFO("Making new Entity {}", i)
        engine.get_component_manager()->set_component<render_component>(entity, tmp_render_cmp);
        engine.get_component_manager()->set_component<transform_component>(entity, tmp_transform_cmp);


    }

    auto iterator = engine.get_component_manager()->get_iterator<render_component>();
    auto iteratorTransform = engine.get_component_manager()->get_iterator<transform_component>();




    program_opt->use();



    while (!window.is_done()) {
        window.Update();


        //Calcular el aspectratio TODO
        glm::mat4 model = glm::identity<glm::mat4>();
        glm::mat4 projection = glm::identity<glm::mat4>();
        glm::mat4 view = glm::lookAt(
            glm::vec3(0.0f, 0.0f, 5.0f), // Camera position
            glm::vec3(0.0f, 0.0f, 0.0f), // Look at origin
            glm::vec3(0.0f, 1.0f, 0.0f)  // Up vector
        );
        projection = glm::perspective(glm::radians(90.0f), (2040.0f) / 1024.0f, 0.1f, 100.0f);

        // render the loaded model
        
        transformSystem(iteratorTransform, &program_opt.value(), model, projection, view,(float)window.get_current_frame());
        draw(iterator);

    	ImGui::ShowDemoWindow();
        window.Render();
        
    }


    return 0;
}
