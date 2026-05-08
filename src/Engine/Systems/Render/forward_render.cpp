#include "Components/light_cmp.hpp"
#include "Components/material_obj_cmp.hpp"
#include "Systems/Render/render_forward.h"


RenderSystem::RenderSystem(Engine& engine)
{
   
    engine_ = &engine;
	render_type_ = kRenderType::FORWARD;

}

void RenderSystem::PreRenderScene() {

}



void RenderSystem::RenderScene(std::shared_ptr<FrameBuffer> frame_buffer, size_t camera, bool active_post)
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

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glEnable(GL_BLEND);
    glBlendFunc(GL_ONE, GL_ZERO);

    int n_lights = 0;
    auto light_iterator = engine_->GetComponentManager()->get_iterator<light_cmp>();
    scene_buffer_->Bind(true);

    for (auto it = light_iterator.begin(); it != light_iterator.last(); ++it)
    {
        if (it.isValid() && (*it).active) {

            if ((*it).type == KLightType::POINT)
            {
                if ((*it).active_shadows)
                {
                    glDisable(GL_BLEND);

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
                    //glBlendFunc(GL_ONE, GL_ZERO);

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
                    ObjectsRender(shadows_prg_.get(),0,true);

                    shadow_buffer_->UnBind();

                    scene_buffer_->Bind();
                   
                }
            }
            glEnable(GL_BLEND);
            ObjectsRender(nullptr,(*it).id);
         
            glBlendFunc(GL_ONE, GL_ONE);
        }
    }

    glBlendFunc(GL_ONE, GL_ZERO);
    scene_buffer_->UnBind();
	PostProcess(frame_buffer, active_post);
}




