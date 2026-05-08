
#include "triangle.hpp"

#include <conio.h>
#include <stdio.h>

#include "Core/engine.hpp"
#include "Core/window.hpp"
#include "Input/phisicalinput.hpp"
#include "Managment/log.hpp"
#include "Managment/LogManager.hpp"

int main(int,char**) {
    Engine engine(false);
    
    auto w = Window::make(&engine,1024,720,"TriangleTest");
    auto& window = w.value();


    if(engine.is_init)
    {
        KM_DEBUG("KM_Graphics v{}.{}", 0, 1)
    }

    Triangle triangle({ 0.0,0.0 });

   
    
    // Setup Dear ImGui style

    window.input.AddAction("Saltar",PhisicalInput::Space);
    window.input.AddAction("Saltar", PhisicalInput::Space);

    window.input.AddAction("Avanzar", PhisicalInput::W);
    window.input.AddAction("Retroceder", PhisicalInput::S);
    window.input.AddAction("Izq", PhisicalInput::A);
    window.input.AddAction("Der", PhisicalInput::D);
    window.input.AddAction("Disparo", PhisicalInput::MouseButtonLeft);

    while (!window.is_done()) {

        window.Update();
        if (window.input.KeyIsPressed("Saltar"))
        {
            //logger.ShowLastLogs();
        }
        if (window.input.KeyIsDown("Disparo"))
        {
            double posx;
            double posy;
            window.input.ReturnMousePosition(&posx, &posy);
            printf(" \n x = %f y = %f", posx, posy);
            window.input.ChangeCursorMode(MouseMode::Hidden);

        }
        if (window.input.KeyIsDown("Avanzar"))
        {
            triangle.MoveTriangle(1);
            printf("\n estoy Avanzando");
        }

        if (window.input.KeyIsDown("Retroceder"))
        {
            triangle.MoveTriangle(2);
            printf("\n estoy Avanzando");
        }

        if (window.input.KeyIsDown("Izq"))
        {
            triangle.MoveTriangle(3);
            printf("\n estoy Avanzando");
        }

        if (window.input.KeyIsDown("Der"))
        {
            triangle.MoveTriangle(4);
            printf("\n estoy Avanzando");
        }
        if (window.input.KeyIsDown("Saltar"))
        {
            printf("\n estoy saltando");
        }
        if (window.input.KeyIsReleased("Saltar"))
        {
            printf("\n Acabo de soltar ");
        }
        triangle.DrawTriangle();
		 //ImGui::ShowDemoWindow();
        window.Render();
        
    //Window is open
    }

   

    return 0;
}
