#include "Engine/window.hpp"

#include <conio.h>
#include <stdio.h>
#include <GLFW/glfw3.h>




int main(int,char**) {
    Engine engine;
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    auto w = Window::make(&engine,2040,1024,"hola");
    auto& window = w.value();

    if(engine.is_init)
    {
        printf("hola");
    }

    while (!window.is_done()) {

        window.Update();
      
        window.Render();

    }

   

    return 0;
}