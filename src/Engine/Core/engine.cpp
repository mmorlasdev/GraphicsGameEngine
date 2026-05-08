
#include "Core/engine.hpp"

#include <cstdio>
#include <cstdlib>
#include "imgui_impl_opengl3.h"
#include <imgui.h>
#include <GLFW/glfw3.h>

#include "Components/audio_cmp.hpp"
#include "Components/render_cmp.hpp"
#include "Components/transform_cmp.hpp"
#include "Components/light_cmp.hpp"
#include "Components/camera_cmp.hpp"
#include "Components/material_obj_cmp.hpp"

#include "Components/scene_object_cmp.hpp"
#include "Managment/log.hpp"
#include <Components/physics_cmp.hpp>

Engine::Engine(bool resizable,int w,int h, std::string name): blinn(0)
{
	if (!core_log_.Init())
	{
		printf("Error in CoreLogger");
		exit(0);
	}

	if (!glfwInit())
	{
		KM_ERROR("Error in GLFW {}", glfwInit())
			exit(0);
	}
	
	// OpenGl Context
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // Entero de la version de OpenGL
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3); //  Decimal de la version de OpenGL
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

	if (resizable)
	{
		glfwWindowHint(GLFW_RESIZABLE, GL_TRUE);
	}
	else
	{
		glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
	}

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	auto window = Window::make(w,  h, name.c_str(), this);
	assert(window.has_value());

	auto w2 = window.value();

	mWindow_ = std::make_shared<Window>(w2);
	mSceneBuffer_ = std::make_unique<FrameBuffer>();
	mGameBuffer_ = std::make_unique<FrameBuffer>();

	mSceneBuffer_->CreateBuffer(800, 600, FrameType::kColorAndDepth);
	mGameBuffer_->CreateBuffer(800, 600, FrameType::kColorAndDepth);

	is_init = true;

	component_manager = std::make_shared<ComponentManager>();
	component_manager->add_component_class<scene_object_cmp>();
	component_manager->add_component_class<render_component>();
	component_manager->add_component_class<transform_component>();
	component_manager->add_component_class<camera_component>();
	component_manager->add_component_class<light_cmp>();
	component_manager->add_component_class<material_cmp>();
	component_manager->add_component_class<audio_component>();
	component_manager->add_component_class<physics_cmp>();

	auto e2 = component_manager->new_entity();
}

std::shared_ptr <ComponentManager> Engine::GetComponentManager()
{
    return component_manager;

}

std::shared_ptr<FrameBuffer> Engine::getSceneBuffer()
{
	return mSceneBuffer_;
}

std::shared_ptr<FrameBuffer> Engine::getGameBuffer()
{
	return mGameBuffer_;
}

void Engine::ActiveGameScene(size_t camera)
{
	mGame_ = camera;
}

std::shared_ptr<Window> Engine::GetMainWindow()
{
	return mWindow_;
}

void Engine::SetMainCamera(size_t camera)
{
	mScene_ = camera;
}

size_t Engine::GetMainCamera()
{
	return mScene_;
}

size_t Engine::GetGameCamera()
{
	return mGame_;
}

bool Engine::isInit()
{
	return is_init;
}

bool Engine::isDone()
{
	return mWindow_->is_done();
}

Engine::~Engine()
{
  	core_log_.Shutdown();
	//glfwTerminate();
}
