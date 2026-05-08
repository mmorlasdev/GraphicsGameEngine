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
    float other[3] = { 0.000001f,0.000001f,0.000001f };
    auto it = iterator.begin();

    for (auto it = iterator.begin(); it != iterator.last(); ++it) {
        glDrawArrays(GL_TRIANGLES, 0, (*it).meshdata->size_);
    }
}

void createCamera(Engine* engine) {
    camera_component tmp_camera_cmp;
    transform_component tmp_transform_cmp;
    tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
    auto entity = engine->get_component_manager()->new_entity();
    tmp_camera_cmp.id_ = entity;
    tmp_camera_cmp.isActivated_ = true;
    engine->get_component_manager()->set_component<camera_component>(entity, tmp_camera_cmp);
    engine->get_component_manager()->set_component<transform_component>(entity, tmp_transform_cmp);
}

void cameraSystem(component_list_iterator<camera_component> iterator, Program* program_opt, Engine *engine/*, float FOVdeg, float nearPlane, float farPlane, Shader& shader, const char* uniform*/) {

    auto it = iterator.begin();

    int proyectionLocation = program_opt->get_uniform_location("projection");
    int viewLocation = program_opt->get_uniform_location("view");

    for (auto it = iterator.begin(); it != iterator.last(); ++it) {
            if ((*it).isActivated_) {
                auto transformCamera = engine->get_component_manager()->get_component<transform_component>((*it).id_);

                // Initializes matrices since otherwise they will be the null matrix
                (*it).view_ = glm::mat4(1.0f);
                (*it).projection_ = glm::mat4(1.0f);

                // Makes camera look in the right direction from the right position
                (*it).view_ = glm::lookAt(
                    glm::vec3(transformCamera->position.x, transformCamera->position.y, transformCamera->position.z), // Camera position
                    glm::vec3(0.0f, 0.0f, 0.0f), // Look at origin
                    glm::vec3(0.0f, 1.0f, 0.0f)  // Up vector
                );
                (*it).view_ = glm::perspective(glm::radians(90.0f), (2040.0f) / 1024.0f, 0.1f, 100.0f);

                // Adds perspective to the scene TODO FOV
                //(*it).projection_ = glm::perspective(glm::radians(FOVdeg), (float)width / height, nearPlane, farPlane);

                // Exports the camera matrix to the Vertex Shader
                program_opt->set_uniform_value(proyectionLocation, T_MAT_4x4, &(*it).projection_[0][0]);
                program_opt->set_uniform_value(viewLocation, T_MAT_4x4, &(*it).view_[0][0]);


            }

    }
    
    }



int main(int, char**) {
    Engine engine;
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    auto w = Window::make(&engine, 2040, 1024, "Program Test");
    auto& window = w.value();

    if (engine.is_init)
    {
        KM_DEBUG("KM_Graphics v{}.{}", 0, 1)
    }

    auto program_opt = Program::make("../../examples/PruebasFragments/prueba.shader");


    if (!program_opt.has_value()) {

        KM_ERROR("Program dont created")

    }

    Mesh myObj("../../assets/suzanne.obj", 0.01f);
    createCamera(&engine);
    for (int i = 0; i < 2; i++)
    {
        render_component tmp_render_cmp;
        transform_component tmp_transform_cmp;
        tmp_transform_cmp.position = { 0.0f, 0.0f,0.0f };
        tmp_transform_cmp.scale = { 2.0f,2.0f ,2.0f };
        tmp_render_cmp.meshdata = myObj.obj_data_;
        auto entity = engine.get_component_manager()->new_entity();
        KM_INFO("Making new Entity {}", i)
         engine.get_component_manager()->set_component<render_component>(entity, tmp_render_cmp);
        engine.get_component_manager()->set_component<transform_component>(entity, tmp_transform_cmp);


    }

    auto render_Iterator = engine.get_component_manager()->get_iterator<render_component>();
    auto transform_Iterator = engine.get_component_manager()->get_iterator<transform_component>();
    auto camera_Iterator = engine.get_component_manager()->get_iterator<camera_component>();




    program_opt->use();



    while (!window.is_done()) {
        window.Update();


        //Calcular el aspectratio TODO
        glm::mat4 model = glm::identity<glm::mat4>();
        //glm::mat4 projection = glm::identity<glm::mat4>();
        //glm::mat4 view = glm::lookAt(
        //    glm::vec3(0.0f, 0.0f, 5.0f), // Camera position
        //    glm::vec3(0.0f, 0.0f, 0.0f), // Look at origin
        //    glm::vec3(0.0f, 1.0f, 0.0f)  // Up vector
        //);
        //projection = glm::perspective(glm::radians(90.0f), (2040.0f) / 1024.0f, 0.1f, 100.0f);

        // render the loaded model

        cameraSystem(camera_Iterator, &program_opt.value(), &engine);
        transformSystem(transform_Iterator, &program_opt.value(), model, (float)window.get_current_frame());
        draw(render_Iterator);

        ImGui::ShowDemoWindow();
        window.Render();

    }


    return 0;
}
