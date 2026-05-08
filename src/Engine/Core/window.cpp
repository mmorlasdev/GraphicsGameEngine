
#include "Core/window.hpp"
#include "Managment/log.hpp"
#include "UI/UImodule.hpp"

std::optional <Window> Window::make(int w, int h, const char* title, Engine* engine) {

	// Make window
	GLFWwindow* new_GL_window = glfwCreateWindow(w, h, title, NULL, NULL);
	
	glfwMakeContextCurrent(new_GL_window); // Crear contexto actual glfw
	glfwSwapInterval(1); //VSinc
	if (!new_GL_window) {
		glfwTerminate();
		KM_ERROR("ERROR INIT WINDOW")
			return std::nullopt;
	}

	int screen_width, screen_height;
	glfwGetFramebufferSize(new_GL_window, &screen_width, &screen_height);
	glViewport(0, 0, screen_width, screen_height);
	
	glewExperimental = GL_TRUE;
	glewInit();
	glEnable(GL_DEPTH_TEST); // enable depth-testing
	glDepthFunc(GL_LESS);
	if(!engine->imgui_init)
	{
		UIModule::OnWindowCreated(new_GL_window);
		engine->imgui_init = true;
	}
	Window new_window{ new_GL_window ,engine};
	
	return new_window;

}
Window::Window(GLFWwindow* w,Engine *engine) : input(w), window_{w}, currente_frame_(0), last_frame_(0), delta_time_(0),
                                               width_(0),
                                               height_(0),
                                               engine_(engine)
{
}

Window::Window(Window& right) : input(right.window_), window_(right.window_), currente_frame_(0), last_frame_(0),
                                delta_time_(0), width_(0),
                                height_(0),
                                engine_(right.engine_)
{
	right.window_ = nullptr;
}

void Window::Update() {


	input.InputUpdate();
	// GLFW Things
	glViewport(0, 0, GetWith(), GetHeight());
	glClearColor(0.0f, 0.0f, 0.0f, 1.00f);

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Update Imgui Interface 
	UIModule::OnWindowUpdateBegin();

	CalculateDeltaTime();
	if (limit_fps_) {
		double frame_end_time = glfwGetTime();
		double frame_duration = frame_end_time - currente_frame_;
		if (frame_duration < target_frame_duration_) {
			std::this_thread::sleep_for(std::chrono::duration<double>(target_frame_duration_ - frame_duration));
		}
	}
	
}

void Window::Render()
{
	UIModule::OnWindowUpdateRender(*engine_);
	glfwPollEvents();
	glfwSwapBuffers(window_);

}


double Window::GetDeltaTime()
{
	return delta_time_;
}


int Window::GetWith()
{
	glfwGetWindowSize(window_, &width_, &height_);
	return width_;
}

int Window::GetHeight()
{
	glfwGetWindowSize(window_, &width_, &height_);

	return height_;
}

void Window::CalculateDeltaTime()
{
	currente_frame_ = glfwGetTime();
	delta_time_ = currente_frame_ - last_frame_;
	last_frame_ = currente_frame_;
}

Window::~Window() {
	if(imgui_created_)
	{
		UIModule::OnWindowClosed();
	}
	if (window_!=nullptr) {
		glfwDestroyWindow(window_);
	}
}
bool Window::is_done() const{
	
    return glfwWindowShouldClose(window_);

}

