#include <conio.h>
#include <stdio.h>
#include <iostream>

#include "Core/window.hpp"
#include "Core/threads.hpp"


void veryComplexFunc() {

}

int TestThread(int a) {
    std::this_thread::sleep_for(std::chrono::seconds(a));
    std::cout << std::this_thread::get_id() << std::endl;
    return a;

}


int main(int,char**) {
    
    Engine engine;
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    auto w = Window::make(&engine,1024,720,"hola");
    auto& window = w.value();
    int a = 1;

   
    JobsSystem j ;


    auto task = j.add([]() { TestThread(2); });

    if (task.valid()) {
       // int testResult = task.get();
     //   std::cout << "Result:"<<testResult << std::endl;
    }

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