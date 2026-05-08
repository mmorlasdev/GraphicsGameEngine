#pragma once
#include "render_base.h"
#include "Components/transform_cmp.hpp"

#include "Renderer/defferred_buffer.hpp"


class RenderDeferred : public RenderBase
{
private:
   
   void DrawScene(Program* program_opt);
   
public:
    void PreRenderScene();
    RenderDeferred(Engine& engine);
	~RenderDeferred() override = default;
    void RenderScene(std::shared_ptr<FrameBuffer> frame_buffer = nullptr,size_t camera = 0,bool active_post = false) override;
   

private:

    transform_component camera_transform_;
    std::unique_ptr<DeferredBuffer> deferred_buffer_;
    std::shared_ptr<Program> light_prog;
	std::shared_ptr<Program> deferred_prog;
  
};
