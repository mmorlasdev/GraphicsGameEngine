#pragma once

#include "Core/engine.hpp"
#include "Renderer/frame_buffer.hpp"
#include "Renderer/program.hpp"
#include <Components/transform_cmp.hpp>
#include "Renderer/custom_mesh.hpp"
#include "Components/camera_cmp.hpp"
#include "Renderer/PostProcess/base_post_process.hpp"
#include <Renderer/sky_box.hpp>

enum class kRenderType
{
    NONE,
    DEFERRED,
    FORWARD
};

class RenderBase
{

protected:

    void LightRender(Program* program_opt, size_t id);
    void SpotShadowsRender(Program* program_opt, size_t id);
    void PointShadowsRender(Program* program_opt, size_t id);
    void CameraRender(Program* program_opt);
    void ObjectsRender(Program* program_opt = nullptr, size_t id = 0,bool shadows = false, bool calculated=false) ;
    void DirectionalShadowsRender(Program* program_opt, size_t id);
	virtual void PreRenderScene() = 0;
    void PostProcess(std::shared_ptr<FrameBuffer> frame_buffer = nullptr, bool active = false);
public:
    RenderBase();
    virtual ~RenderBase() = default;
    virtual void RenderScene(std::shared_ptr<FrameBuffer> frame_buffer, size_t camera, bool active_post) = 0;
	void AddPostProcess(std::string name,std::shared_ptr<BasePostProcess> post_process);
    std::shared_ptr<BasePostProcess> GetPostProcess(std::string postprocess) { return post_process_[postprocess]; };
    void SetSkybox(std::vector<std::string> faces) { skybox_ = std::make_shared<Skybox>(faces); };
    std::shared_ptr<Skybox> GetSkybox() { return skybox_; };
protected:

    Engine* engine_;
    std::shared_ptr<Program> shadows_prg_;
    std::shared_ptr<Program> point_shadows_prg_;
	std::shared_ptr <Program> skybox_prg_;
    std::unique_ptr<FrameBuffer> shadow_buffer_;
    std::unique_ptr<FrameBuffer> point_shadow_buffer_;
	std::shared_ptr<FrameBuffer> scene_buffer_;
	
	
	camera_component *camera_;
    kRenderType render_type_;
	std::shared_ptr<Skybox> skybox_ = nullptr;
    
	std::map<std::string,std::shared_ptr<BasePostProcess>> post_process_;
    std::unique_ptr<CustomMesh> quad_;
};

