#include "Renderer/PostProcess/negative_post_process.hpp"
#include <cassert>

NegativePostProcess::NegativePostProcess(std::string &rute)
{
    auto prog_opt = Program::make(rute);
    assert(prog_opt);
    post_process_prg = std::make_shared<Program>(std::move(prog_opt.value()));
    pixel_h_ = 1.0f;
    pixel_w_ = 1.0f;
    render_h_ = 1.0f;
    render_w_ = 1.0f;
    vx_offset_ = 0.0f;
}

void NegativePostProcess::Blind()
{
    post_process_prg->use();
    int vx_offset = post_process_prg->GetUniformLocation("vx_offset");
    post_process_prg->SetUniformValue(vx_offset, T_FLOAT_1, &vx_offset_);

    int render_x = post_process_prg->GetUniformLocation("rt_w");
    post_process_prg->SetUniformValue(render_x, T_FLOAT_1, &render_w_);

    int render_y = post_process_prg->GetUniformLocation("rt_h");
    post_process_prg->SetUniformValue(render_y, T_FLOAT_1, &render_h_);

    int pixel_w = post_process_prg->GetUniformLocation("pixel_w");
    post_process_prg->SetUniformValue(pixel_w, T_FLOAT_1, &pixel_w_);

    int pixel_h = post_process_prg->GetUniformLocation("pixel_h");
    post_process_prg->SetUniformValue(vx_offset, T_FLOAT_1, &pixel_h_);
}
