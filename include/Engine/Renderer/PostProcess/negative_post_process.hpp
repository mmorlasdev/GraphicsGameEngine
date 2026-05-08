#pragma once
#include "Renderer/program.hpp"
#include <string>
#include <memory>
#include "Renderer/PostProcess/base_post_process.hpp"
class NegativePostProcess : public BasePostProcess
{
public:
	NegativePostProcess(std::string& rute);
	void Blind() override;
	void setVxOffset(float vx_offset) { this->vx_offset_ = vx_offset_; }
	void setRenderSize(float render_w, float render_h) { render_w_ = render_w; render_h_ = render_h; }
	void setPixelSize(float pixel_w, float pixel_h) { pixel_w = pixel_w; pixel_h = pixel_h; }

private:
	NegativePostProcess() = default;
	float vx_offset_ = 0.0f;
	float render_w_ = 0.0f;
	float render_h_ = 0.0f;
	float pixel_w_ = 0.0f;
	float pixel_h_ = 0.0f;
};
