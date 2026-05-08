#include "Systems/Render/render_deferred.h"
#include <glm/ext/matrix_clip_space.hpp>
#include "Components/camera_cmp.hpp"
#include "Components/light_cmp.hpp"
#include "Components/material_obj_cmp.hpp"


RenderDeferred::RenderDeferred(Engine& engine)
{
    engine_ = &engine;
    deferred_buffer_ = std::make_unique<DeferredBuffer>();
    deferred_buffer_->CreateBuffer(1024, 1024);
	render_type_ = kRenderType::DEFERRED;
    std::string path = "../../shaders/Deferred/light.shader";
    auto light = Program::make(path);
    assert(light);
    light_prog = std::make_shared<Program>(std::move(light.value()));
    auto defered = Program::make("../../shaders/Deferred/base_deferred/deferred_test.shader");
    assert(defered);
    deferred_prog = std::make_shared<Program>(std::move(defered.value()));
    
}

void RenderDeferred::PreRenderScene(){

    deferred_buffer_->Bind();
    
    ObjectsRender(nullptr, 0, false, false);

    if (skybox_ != nullptr)
    {
        if (skybox_->getActive()) {

            glDepthMask(GL_FALSE);
            glDepthFunc(GL_LEQUAL);
            skybox_prg_->use();
            int viewLocation = skybox_prg_->GetUniformLocation("u_v_matrix");
            int proyectionLocation = skybox_prg_->GetUniformLocation("u_p_matrix");
            glm::mat4 view = glm::mat4(glm::mat3(camera_->view_));
            skybox_prg_->SetUniformValue(proyectionLocation, T_MAT_4x4, &camera_->projection_[0][0]);
            skybox_prg_->SetUniformValue(viewLocation, T_MAT_4x4, &view[0][0]);
            skybox_->Draw();
            glDepthMask(GL_TRUE);

        }
    }
    
    deferred_buffer_->UnBind();

}

void RenderDeferred::RenderScene(std::shared_ptr<FrameBuffer> frame_buffer,size_t camera, bool active_post)
{
    size_t id = 0;
    if (camera == 0)
    {
        id = engine_->GetMainCamera();
    }
    else
    {
        id = camera;
    }

    camera_ = engine_->GetComponentManager()->get_component<camera_component>(id);

    PreRenderScene();

    scene_buffer_->Bind(true);
   
    int n_lights = 0;
    auto light_iterator = engine_->GetComponentManager()->get_iterator<light_cmp>();

    for (auto it = light_iterator.begin(); it != light_iterator.last(); ++it)
    {
        if (it.isValid() && (*it).active) {


            if ((*it).type == KLightType::POINT)
            {
                if ((*it).active_shadows)
                {
                    glDisable(GL_BLEND);
                    //glBlendFunc(GL_ONE, GL_ZERO);

                    point_shadow_buffer_->Bind(true);
                    point_shadows_prg_->use();


                    PointShadowsRender(point_shadows_prg_.get(), (*it).id);
                    ObjectsRender(point_shadows_prg_.get(), 0, true);

                    point_shadow_buffer_->UnBind();
                    scene_buffer_->Bind();

                }

            }
            else if ((*it).type == KLightType::SPOT)
            {
                if ((*it).active_shadows)
                {
                    glDisable(GL_BLEND);

                    shadow_buffer_->Bind(true);
                    shadows_prg_->use();

                    SpotShadowsRender(shadows_prg_.get(), (*it).id);
                    ObjectsRender(shadows_prg_.get(), 0, true);

                    shadow_buffer_->UnBind();
                    scene_buffer_->Bind();

                }
            }
            else if ((*it).type == KLightType::DIRECTIONAL)
            {
                if ((*it).active_shadows)
                {
                    glDisable(GL_BLEND);

                    shadow_buffer_->Bind(true);
                    shadows_prg_->use();

                    DirectionalShadowsRender(shadows_prg_.get(), (*it).id);
                    ObjectsRender(shadows_prg_.get(), 0, true);
                    shadow_buffer_->UnBind();
                    scene_buffer_->Bind();

                }
            }
            else if ((*it).type == KLightType::AMBIENT)
            {
               
            }

            light_prog.get()->use();
            LightRender(light_prog.get(), (*it).id);
            CameraRender(light_prog.get());
            DrawScene(light_prog.get());
			n_lights++;
        }
    }
    if (n_lights==0) {
        CameraRender(deferred_prog.get());
        DrawScene(deferred_prog.get());
    }
    
   
    glBlendFunc(GL_ONE, GL_ZERO);
    

    scene_buffer_->UnBind();

	PostProcess(frame_buffer, active_post);

}

void RenderDeferred::DrawScene(Program* program_opt)
{
    glActiveTexture(GL_TEXTURE5);
    int tmp = 5;
    int gpostion = program_opt->GetUniformLocation("gPosition");
    program_opt->SetUniformValue(gpostion, T_INT_1, &tmp);
    glBindTexture(GL_TEXTURE_2D, deferred_buffer_->getPositionId());

    tmp = 6;
    glActiveTexture(GL_TEXTURE6);
    int gNormal = program_opt->GetUniformLocation("gNormal");
    program_opt->SetUniformValue(gNormal, T_INT_1, &tmp);
    glBindTexture(GL_TEXTURE_2D, deferred_buffer_->getNormalId());

    tmp = 7;
    glActiveTexture(GL_TEXTURE7);
    int gAlbedoSpec = program_opt->GetUniformLocation("gAlbedoSpec");
    program_opt->SetUniformValue(gAlbedoSpec, T_INT_1, &tmp);
    glBindTexture(GL_TEXTURE_2D, deferred_buffer_->GetColorSpecId());

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_BLEND);
    glDepthMask(GL_FALSE);

    glBindVertexArray(quad_->getVAO());
    glDrawElements(GL_TRIANGLES,  static_cast<GLsizei>(quad_->GetIndicesSize()), GL_UNSIGNED_INT, 0);

    glBlendFunc(GL_ONE, GL_ONE);

	glBindFramebuffer(GL_READ_BUFFER, scene_buffer_->getID());
    glBindFramebuffer(GL_DRAW_BUFFER, 0);
    glBlitFramebuffer(0, 0, engine_->getSceneBuffer()->getWidth(), scene_buffer_->getHeight(), 0,
        0, scene_buffer_->getWidth(), scene_buffer_->getHeight(), GL_DEPTH_BUFFER_BIT, GL_NEAREST);
    glDepthMask(GL_TRUE);

    
}

