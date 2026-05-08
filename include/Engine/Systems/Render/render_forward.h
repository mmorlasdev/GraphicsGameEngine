#pragma once

#include "render_base.h"
#include "Components/render_cmp.hpp"
#include "Components/transform_cmp.hpp"


class RenderSystem : public RenderBase
{

private :
	 void PreRenderScene()override;
public:
	RenderSystem(Engine& engine);
	~RenderSystem() override = default;

    void RenderScene(std::shared_ptr<FrameBuffer> frame_buffer = nullptr,size_t camera = 0, bool active_post = false) override;

private:

	std::vector< std::function<void()>> render_functions_;
	std::vector<std::shared_ptr<Program>> programs_;


};
