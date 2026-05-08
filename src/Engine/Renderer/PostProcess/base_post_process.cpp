#include "Renderer/PostProcess/base_post_process.hpp"
#include <cassert>

DefaultPostProcess::DefaultPostProcess(std::string& rute)
{
    auto light = Program::make(rute);
    assert(light);
    post_process_prg = std::make_shared<Program>(std::move(light.value()));
}

 void DefaultPostProcess::Blind()
{
	post_process_prg->use();
}


