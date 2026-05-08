#include "Renderer/PostProcess/kernel_post_process.hpp"
#include <cassert>

KernelPostProcess::KernelPostProcess(const std::string& rute)
{
    auto prog_opt = Program::make(rute);
    assert(prog_opt);
    post_process_prg = std::make_shared<Program>(std::move(prog_opt.value()));
	render_h_ = 0.0f;
	render_w_ = 0.0f;

	kernel[0] = 1.0f;
	kernel[1] = 1.0f;
	kernel[2] = 1.0f;
	kernel[3] = 1.0f;
	kernel[4] = -8.0f;
	kernel[5] = 1.0f;
	kernel[6] = 1.0f;
	kernel[7] = 1.0f;
	kernel[8] = 1.0f;
}

 void KernelPostProcess::Blind()
{
	post_process_prg->use();

    int render_x = post_process_prg->GetUniformLocation("rt_w");
    post_process_prg->SetUniformValue(render_x, T_FLOAT_1, &render_w_);

	int render_y = post_process_prg->GetUniformLocation("rt_h");
    post_process_prg->SetUniformValue(render_y, T_FLOAT_1, &render_h_);

	for (int i = 0; i < 9; i++) {
		std::string kernel_name = "kernel[" + std::to_string(i) + "]";
		int kernel_loc = post_process_prg->GetUniformLocation(kernel_name.c_str());
		post_process_prg->SetUniformValue(kernel_loc, T_FLOAT_1, &kernel[i]);
	}

}


