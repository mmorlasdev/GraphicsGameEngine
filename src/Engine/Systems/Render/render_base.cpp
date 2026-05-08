
#include "Systems/Render/render_base.h"
#include <Components/light_cmp.hpp>
#include <Components/camera_cmp.hpp>
#include <Components/material_obj_cmp.hpp>
#include "Components/render_cmp.hpp"
#include "Renderer/PostProcess/negative_post_process.hpp"
#include "Renderer/PostProcess/kernel_post_process.hpp"
#include "Renderer/PostProcess/blur_post_process.hpp"


RenderBase::RenderBase() {

	engine_ = nullptr;
	render_type_ = kRenderType::NONE;
    
    auto shadows = Program::make("../../shaders/Shadows/shadows.shader");
    assert(shadows);
    shadows_prg_ = std::make_shared<Program>(std::move(shadows.value()));

    auto point_shadows = Program::make("../../shaders/Shadows/point_shadows.shader");
    assert(point_shadows);
    point_shadows_prg_ = std::make_shared<Program>(std::move(point_shadows.value()));

    auto skybox = Program::make("../../shaders/SkyBox/skybox.shader");
    assert(point_shadows);
    skybox_prg_ = std::make_shared<Program>(std::move(skybox.value()));

    shadow_buffer_ = std::make_unique<FrameBuffer>();
    shadow_buffer_->CreateBuffer(1024, 1024, FrameType::kDephtNormal);

    point_shadow_buffer_ = std::make_unique<FrameBuffer>();
    point_shadow_buffer_->CreateBuffer(1024, 1024, FrameType::kDephtCube);
	camera_ = nullptr;
    std::vector<Vertex> vertices = {
        // Posiciones de los vértices      // Normales        // Coordenadas UV
        {{-1.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}},   // Vértice 0
        {{-1.0f, -1.0f,0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}},   // Vértice 1
        {{1.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}},   // Vértice 2
        {{1.0f, -1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}}    // Vértice 3
    };

    quad_ = std::make_unique<CustomMesh>(vertices, std::vector<unsigned int>{0, 3, 1, 0, 2, 3});
	scene_buffer_ = std::make_shared<FrameBuffer>();
    scene_buffer_->CreateBuffer(1024, 1024, FrameType::kColorAndDepth);
	std::string path_post_process = "../../shaders/PostProcess/Basic/basic.shader";
	DefaultPostProcess base(path_post_process);
    base.SetActive(true);

	post_process_.emplace("Base", std::make_shared<DefaultPostProcess>(std::move(base)));

    std::string path_pixel = "../../shaders/PostProcess/Pixel/pixel.shader";
    NegativePostProcess pixel(path_pixel);
	pixel.setRenderSize(1024, 1024);
	pixel.setPixelSize(15.0f, 10.0f);
	pixel.setVxOffset(10.0f);
    pixel.SetActive(false);
	post_process_.emplace("Negative", std::make_shared<NegativePostProcess>(std::move(pixel)));

    KernelPostProcess kernel("../../shaders/PostProcess/Gaussian/gaussian.shader");
    kernel.setRenderSize(1024, 1024);
	//float kernel_array[9] = { 0.0f, -1.0f, 0.0f, -1.0f, 5.0f, -1.0f, 0.0f, 1.0f, 0.0f };
    //float kernel_array[9] = { 1.0f /9.0f,1.0f / 9.0f, 1.0f / 9.0f, 1.0f / 9.0f, 1.0f / 9.0f, 1.0f / 9.0f,1.0f / 9.0f, 1.0f / 9.0f,1.0f / 9.0f };
    //float kernel_array[9] = { -2.0f, -1.0f, 0.0f, -1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 2.0f };
//	kernel.setKernel(kernel_array);
  //  kernel.SetActive(false);
    post_process_.emplace("kernel", std::make_shared<KernelPostProcess>(std::move(kernel)));

    std::string path_blur= "../../shaders/PostProcess/Blur/blur.shader";
    BlurPostProcess blur(path_blur);
    blur.SetActive(false);
    post_process_.emplace("Blur", std::make_shared<BlurPostProcess>(std::move(blur)));

}

void RenderBase::AddPostProcess(std::string name,std::shared_ptr<BasePostProcess> post_process)
{
    auto pair = std::make_pair(name, post_process);
    post_process_.insert(pair);
}


void RenderBase::LightRender(Program* program_opt, size_t id)
{
    const auto light = engine_->GetComponentManager()->get_component<light_cmp>(id);

	const int light_color = program_opt->GetUniformLocation("light.color");
    program_opt->SetUniformValue(light_color, EUniformType::T_FLOAT_3, &light->color.x);

    const int light_uniform_active_shadows = program_opt->GetUniformLocation("light.active_shadows");
    program_opt->SetUniformValue(light_uniform_active_shadows, EUniformType::T_INT_1, &light->active_shadows);

    const auto lightSpaceMatrixUniform = program_opt->GetUniformLocation("lightSpaceMatrix");
    program_opt->SetUniformValue(lightSpaceMatrixUniform, T_MAT_4x4, &light->light_space_matrix[0][0]);

    const int light_uniform_specular_strength = program_opt->GetUniformLocation("light.specular_strength");
    program_opt->SetUniformValue(light_uniform_specular_strength, EUniformType::T_FLOAT_1, &light->specular_strength);

    const int light_uniform_directional_direction = program_opt->GetUniformLocation("light.direction");
    program_opt->SetUniformValue(light_uniform_directional_direction, EUniformType::T_FLOAT_3, &light->direction.x);

    auto light_uniform_attenuation = program_opt->GetUniformLocation("light.attenuation");
    program_opt->SetUniformValue(light_uniform_attenuation, T_FLOAT_3, &light->attenuation.x);

    auto _light_uniform_cut_off = program_opt->GetUniformLocation("light.cut_off");
    program_opt->SetUniformValue(_light_uniform_cut_off, T_FLOAT_1, &light->cut_off);

    auto light_uniform_outer_cut_off = program_opt->GetUniformLocation("light.outer_cut_off");
    program_opt->SetUniformValue(light_uniform_outer_cut_off, T_FLOAT_1, &light->outer_cut_off);

    auto light_uniform_type = program_opt->GetUniformLocation("light.type");
    int type = static_cast<int>(light->type);
    program_opt->SetUniformValue(light_uniform_type, T_INT_1, &type);

    if(light->type!=KLightType::DIRECTIONAL && light->type != KLightType::AMBIENT)
    {
        auto transform = engine_->GetComponentManager()->get_component<transform_component>(id);
		light->position = transform->worldposition;
    }

    auto light_uniform_position = program_opt->GetUniformLocation("light.position");
    program_opt->SetUniformValue(light_uniform_position, EUniformType::T_FLOAT_3, &light->position.x);

    int farPlaneLocation = program_opt->GetUniformLocation("light.far_plane");
    program_opt->SetUniformValue(farPlaneLocation, T_FLOAT_1, &light->far_plane);

    int tmp_value_allocator = 1;
    glActiveTexture(GL_TEXTURE1);
    int texture_location = program_opt->GetUniformLocation("shadowMap");
    program_opt->SetUniformValue(texture_location, T_INT_1, &tmp_value_allocator);
    GLuint shadow_texture = shadow_buffer_->GetTexture();
    glBindTexture(GL_TEXTURE_2D, shadow_texture);

    tmp_value_allocator = 2;
    glActiveTexture(GL_TEXTURE2);
    texture_location = program_opt->GetUniformLocation("shadowCubeMap");
    program_opt->SetUniformValue(texture_location, T_INT_1, &tmp_value_allocator);
    GLuint lol = point_shadow_buffer_->GetTexture();
    glBindTexture(GL_TEXTURE_CUBE_MAP, lol);

}
void RenderBase::CameraRender(Program* program_opt)
{
    int proyectionLocation = program_opt->GetUniformLocation("u_p_matrix");
    int viewLocation = program_opt->GetUniformLocation("u_v_matrix");
    int cameraPosition = program_opt->GetUniformLocation("u_camera_position");

    if (camera_->id_ != 0)
    {

        auto transform = engine_->GetComponentManager()->get_component<transform_component>(camera_->id_);
        program_opt->SetUniformValue(proyectionLocation, T_MAT_4x4, &camera_->projection_[0][0]);
        program_opt->SetUniformValue(viewLocation, T_MAT_4x4, &camera_->view_[0][0]);
        program_opt->SetUniformValue(cameraPosition, T_FLOAT_3, &transform->position.x);

    }
}

void RenderBase::ObjectsRender(Program* program_opt,size_t id,bool shadows,bool calculated)
{
    auto iterator_render = engine_->GetComponentManager()->get_iterator<scene_object_cmp>();

   
    for (auto it = iterator_render.begin(); it != iterator_render.last(); ++it) {

        if (it.isValid())
        {

            auto model = engine_->GetComponentManager()->get_component<transform_component>((*it).id);
            auto render = engine_->GetComponentManager()->get_component<render_component>((*it).id);
            auto mat = engine_->GetComponentManager()->get_component<material_cmp>((*it).id);
            auto camera = engine_->GetComponentManager()->get_component<camera_component>((*it).id);
            if (!camera && (*it).active) {

         
	            if(mat){
           			if(!shadows)
		            {
		                if(render_type_ == kRenderType::FORWARD)
		                {

                            if (mat->type == material_type::DEFAULT) {
                                program_opt = Basic_Source::base_shader.get();
                            }
                            else
                            {
                                program_opt = mat->program_forward.get();
                            }

		                }
                        else if (render_type_ == kRenderType::DEFERRED && !calculated)
                        {
                            if (mat->type == material_type::DEFAULT) {
                                program_opt = Basic_Source::base_deferred.get();
                            }
                            else
                            {
                                program_opt = mat->program_deferred.get();
                            }
                        }

		                program_opt->use();
		                if (mat->type == material_type::DEFAULT)
		                {
		                    for (int i = 0; i < mat->textures_.size(); i++)
		                    {
		                        glActiveTexture(GL_TEXTURE3 + i); // activate proper texture unit before binding
		                        // retrieve texture number (the N in diffuse_textureN)
		                        if (mat->textures_[i].type_ == TextureType::texture_diffuse)
		                        {
		                            int texture_location = program_opt->GetUniformLocation("u_texture_diffuse");
		                            int tmp = 3;
		                            program_opt->SetUniformValue(texture_location, T_INT_1, &tmp);
		                            glBindTexture(GL_TEXTURE_2D, mat->textures_[i].id_);

		                        }
		                        else if (mat->textures_[i].type_ == TextureType::texture_specular)
		                        {
		                            int texture_location = program_opt->GetUniformLocation("u_texture_specular");
		                            int tmp = 4;
		                            program_opt->SetUniformValue(texture_location, T_INT_1, &tmp);
		                            glBindTexture(GL_TEXTURE_2D, mat->textures_[i].id_);

		                        }

		                    }
		                }
		                else
		                {

		                    for (auto& value : mat->comp) {
								
		                        int value_location = program_opt->GetUniformLocation(value.name.c_str());
		                        if (value.type == T_INT_1 || value.type == T_INT_2 || value.type == T_INT_3 || value.type == T_INT_4)
		                        {
                                    
		                            program_opt->SetUniformValue(value_location, value.type, &value.int_value);
		                        }
		                        else if (value.type == T_UINT_1 || value.type == T_UINT_2 || value.type == T_UINT_3 || value.type == T_UINT_4)
		                        {
                                   
		                            program_opt->SetUniformValue(value_location, value.type,& value.uint_value);
		                        }
		                        else
		                        {
                                
		                            program_opt->SetUniformValue(value_location, value.type, &value.float_value);
		                        }
		                    }
		                }

                        if (id != 0) { LightRender(program_opt, id); }
		            }
	            }
	            if(program_opt){
	                CameraRender(program_opt);
                    if (model) {
                        int modelLocation = program_opt->GetUniformLocation("u_m_matrix");
                        program_opt->SetUniformValue(modelLocation, T_MAT_4x4, &model->modelParent[0][0]);
                    }
                    if (render) {
                        glBindVertexArray(render->meshData->VAO_);
                        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(render->meshData->indices_.size()), GL_UNSIGNED_INT, 0);

                    }

	            }
	           
            }
        }
    }
        
}

void RenderBase::DirectionalShadowsRender(Program* program_opt, size_t id)
{
    auto light = engine_->GetComponentManager()->get_component<light_cmp>(id);
    auto transform = engine_->GetComponentManager()->get_component<transform_component>(camera_->id_);


    glm::mat4 lightProjection = glm::ortho(-light->shadow_directional_ortho_distance, light->shadow_directional_ortho_distance,
                                            -light->shadow_directional_ortho_distance, light->shadow_directional_ortho_distance, 
                                            light->near_plane, light->far_plane);

        light->position = glm::vec3(transform->position.x + (-1.0f * light->direction.x) * light->shadow_directional_distance_,
         transform->position.y + light->shadow_directional_distance_,
         transform->position.z + (-1.0f * light->direction.z) * light->shadow_directional_distance_);

    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    float dot = glm::dot(light->direction, up);

    dot = glm::abs(dot);

    if (dot > 0.9f)
    {
        up = glm::vec3(0.0f, 0.0f, 1.0f);
    }

    glm::vec3 right = glm::normalize(glm::cross(up, light->direction));
    up = glm::cross(light->direction, right);

    glm::mat4 lightView = glm::lookAt(light->position, light->position + light->direction, up);
    light->light_space_matrix = lightProjection * lightView;

    const auto lightSpaceMatrixUniform = program_opt->GetUniformLocation("lightSpaceMatrix");
    program_opt->SetUniformValue(lightSpaceMatrixUniform, T_MAT_4x4, &light->light_space_matrix[0][0]);

    const auto light_position = program_opt->GetUniformLocation("light_position");
    program_opt->SetUniformValue(light_position, T_MAT_4x4, &light->position.x);
}

void RenderBase::SpotShadowsRender(Program* program_opt, size_t id)
{
    auto light = engine_->GetComponentManager()->get_component<light_cmp>(id);
    auto lightPos = engine_->GetComponentManager()->get_component<transform_component>(id);

    //float aspectw = engine_->GetMainWindow()->GetWith();
    //float aspecth = engine_->GetMainWindow()->GetHeight();

    float aspectw = (float)shadow_buffer_->getWidth();
    float aspecth = (float)shadow_buffer_->getHeight();
    float aspect = aspectw / aspecth;


    glm::mat4 lightProjection = glm::perspective(glm::radians(90.0f), aspect, light->near_plane, light->far_plane);

    glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);

    float dot = glm::dot(light->direction, up);

    dot = glm::abs(dot);

    //if (dot > 0.9f)
    //{
    //    up = glm::vec3(0.0f, 1.0f, 0.0f);
    //}

    glm::vec3 right = glm::normalize(glm::cross(up, light->direction));
    up = glm::cross(light->direction, right);

    glm::mat4 lightView = glm::lookAt(lightPos->worldposition, lightPos->worldposition + light->direction, up);
    light->light_space_matrix = lightProjection * lightView;

    const auto lightSpaceMatrixUniform = program_opt->GetUniformLocation("lightSpaceMatrix");
    program_opt->SetUniformValue(lightSpaceMatrixUniform, T_MAT_4x4, &light->light_space_matrix[0][0]);

}


void RenderBase::PointShadowsRender(Program* program_opt, size_t id)
{
    auto light = engine_->GetComponentManager()->get_component<light_cmp>(id);
    auto lightPos = engine_->GetComponentManager()->get_component<transform_component>(id);


    //float aspectw = engine_->GetMainWindow()->GetWith();
    //float aspecth = engine_->GetMainWindow()->GetHeight();

    float aspectw = (float)point_shadow_buffer_->getWidth();
    float aspecth = (float)point_shadow_buffer_->getHeight();
    float aspect = aspectw / aspecth;


    glm::mat4 lightProjection = glm::perspective(glm::radians(90.0f), aspect, light->near_plane, light->far_plane);


    std::vector<glm::mat4> shadowTransforms;

    shadowTransforms.push_back(lightProjection * glm::lookAt(lightPos->worldposition, lightPos->worldposition + glm::vec3(1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    shadowTransforms.push_back(lightProjection * glm::lookAt(lightPos->worldposition, lightPos->worldposition + glm::vec3(-1.0f, 0.0f, 0.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    shadowTransforms.push_back(lightProjection * glm::lookAt(lightPos->worldposition, lightPos->worldposition + glm::vec3(0.0f, 1.0f, 0.0f), glm::vec3(0.0f, 0.0f, 1.0f)));
    shadowTransforms.push_back(lightProjection * glm::lookAt(lightPos->worldposition, lightPos->worldposition + glm::vec3(0.0f, -1.0f, 0.0f), glm::vec3(0.0f, 0.0f, -1.0f)));
    shadowTransforms.push_back(lightProjection * glm::lookAt(lightPos->worldposition, lightPos->worldposition + glm::vec3(0.0f, 0.0f, 1.0f), glm::vec3(0.0f, -1.0f, 0.0f)));
    shadowTransforms.push_back(lightProjection * glm::lookAt(lightPos->worldposition, lightPos->worldposition + glm::vec3(0.0f, 0.0f, -1.0f), glm::vec3(0.0f, -1.0f, 0.0f)));


    for (unsigned int i = 0; i < 6; ++i) {

        int proyectionLocation = program_opt->GetUniformLocation(std::string("shadowMatrices[" + std::to_string(i) + "]").c_str());
        glm::mat4 tmpTransform = shadowTransforms[i];
        program_opt->SetUniformValue(proyectionLocation, T_MAT_4x4, &tmpTransform[0][0]);
    }
    int farPlaneLocation = program_opt->GetUniformLocation("far_plane");
    program_opt->SetUniformValue(farPlaneLocation, T_FLOAT_1, &light->far_plane);
    int lightPosLocation = program_opt->GetUniformLocation("lightPos");
    program_opt->SetUniformValue(lightPosLocation, T_FLOAT_3, &lightPos->worldposition[0]);

}

void RenderBase::PostProcess(std::shared_ptr<FrameBuffer> frame_buffer,bool active )
{
    if (frame_buffer == nullptr)
    {
        frame_buffer = engine_->getSceneBuffer();
    }
	frame_buffer->Bind(true);
   
   

    if (active) {
        for (auto& value : post_process_)
        {
            if (value.second->IsActive()) {

                value.second->Blind();
                glActiveTexture(GL_TEXTURE1);
                int tmp = 1;
                int gpostion = value.second->GetProgram()->GetUniformLocation("u_texture");
                value.second->GetProgram()->SetUniformValue(gpostion, T_INT_1, &tmp);
                glBindTexture(GL_TEXTURE_2D, scene_buffer_->GetTexture());
                glBindVertexArray(quad_->getVAO());
                glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(quad_->GetIndicesSize()), GL_UNSIGNED_INT, 0);
                glBindVertexArray(0);
            }

        }
    }
    else {
        post_process_["Base"]->Blind();
        glActiveTexture(GL_TEXTURE1);
        int tmp = 1;
        int gpostion = post_process_["Base"]->GetProgram()->GetUniformLocation("u_texture");
        post_process_["Base"]->GetProgram()->SetUniformValue(gpostion, T_INT_1, &tmp);
        glBindTexture(GL_TEXTURE_2D, scene_buffer_->GetTexture());
        glBindVertexArray(quad_->getVAO());
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(quad_->GetIndicesSize()), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

   
   

    frame_buffer->UnBind();
}



