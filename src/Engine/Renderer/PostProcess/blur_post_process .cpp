#include "Renderer/PostProcess/blur_post_process.hpp"
#include <cassert>

BlurPostProcess::BlurPostProcess(const std::string& rute)
{
    auto prog_opt = Program::make(rute);
    assert(prog_opt);
    post_process_prg = std::make_shared<Program>(std::move(prog_opt.value()));

}

 void BlurPostProcess::Blind()
{
	post_process_prg->use();
    int u_horizontal = post_process_prg->GetUniformLocation("horizontal");
	int tmp = horizontal_;
    post_process_prg->SetUniformValue(u_horizontal, T_INT_1, &tmp);

	int u_spread = post_process_prg->GetUniformLocation("spreadBlur");
    post_process_prg->SetUniformValue(u_spread, T_FLOAT_1, &spread_blur_);

}


