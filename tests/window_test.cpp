

#include <conio.h>

#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"



int main(int, char**) {
    Engine engine;

    auto w = Window::make(&engine, 1024, 720, "hola");
    auto& window = w.value();

    if (engine.is_init)
    {
        KM_DEBUG("KM_Graphics v{}.{}", 0,1)
    }


    while (!window.is_done()) {

        window.Update();

        window.Render();
    }



    return 0;
}

