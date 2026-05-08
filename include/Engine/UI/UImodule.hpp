#pragma once
#include <imgui.h>
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "Core/engine.hpp"

class  UIModule {
public:

    static void OnWindowCreated(GLFWwindow* window);
    static void OnWindowClosed();
    static void OnWindowUpdateBegin();
    static void OnWindowUpdateRender(Engine& Engine);
    static void ShowExampleAppDockSpace(bool* p_open);

};
