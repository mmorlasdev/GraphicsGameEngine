#pragma once
#include "Renderer/program.hpp"
#include <string>
#include <memory>
#include "Renderer/PostProcess/base_post_process.hpp"
class KernelPostProcess : public BasePostProcess
{
public:
	KernelPostProcess(const std::string& rute);
	void Blind() override;

	void setRenderSize(float render_w, float render_h) { render_w_ = render_w; render_h_ = render_h; }
	void setKernel(float kernel[9]) {
		for (int i = 0; i < 9; i++) {
			this->kernel[i] = kernel[i];
		}
	}
private:
	KernelPostProcess() = default;
	float render_w_ = 0.0f;
	float render_h_ = 0.0f;
	float kernel[9];
};
