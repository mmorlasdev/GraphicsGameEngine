#pragma once
#include "Renderer/program.hpp"
#include <string>
#include <memory>
#include "Renderer/PostProcess/base_post_process.hpp"
class BlurPostProcess : public BasePostProcess
{
public:
	BlurPostProcess(const std::string& rute);
	void Blind() override;
	void sethorizontal(bool horizontal) { this->horizontal_ = horizontal_; }
	void setSpreadBlur(float spread_blur) { spread_blur_ = spread_blur; }
	
private:
	BlurPostProcess() = default;
	bool horizontal_= 0.0f;
	float spread_blur_ = 2.0f;

};
