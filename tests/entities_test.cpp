#include <Core/entities.hpp>
#include <Core/engine.hpp>
#include <Core/window.hpp>

#include "triangle.hpp"
#include "Managment/log.hpp"

unsigned int entity;

struct ComponentLife
{
	int value;
	

	void insetValue(int valor)
	{
		value = valor;
	}
};
int main(int, char**) {
	Engine engine;
    auto w = Window::make(&engine,1024,720,"KM_Graphics");
    auto& window = w.value();

    if(engine.is_init)
    {
		KM_DEBUG("KM_Graphics v{}.{}", 0, 1)

    }
	window.input.AddAction("Saltar", PhisicalInput::Space);

	window.input.AddAction("Avanzar", PhisicalInput::W);
	window.input.AddAction("Retroceder", PhisicalInput::S);
	window.input.AddAction("Izq", PhisicalInput::A);
	window.input.AddAction("Der", PhisicalInput::D);
	window.input.AddAction("Disparo", PhisicalInput::MouseButtonLeft);
	ComponentManager component_manager;

	component_manager.add_component_class<Triangle>();
	srand((unsigned int)time(NULL));

	//auto component_created = component_manager.component_classes_.find(typeid(Position).hash_code());
	// se ha privatizado el component class preguntar si no habria que hacerlo 
	for (int i = 0; i < 1000; i++) {
		auto entity = component_manager.new_entity();
		int randomx = -100 + rand() % 200;
		int randomy = -100 + rand() % 200;

		Triangle triangle{ { (float)randomx, (float)randomy } ,true};
		component_manager.set_component<Triangle>(entity, triangle);
	}

	auto iterator = component_manager.get_iterator<Triangle>();

	while (!window.is_done()) {

		window.Update();

		ImGui::ShowMetricsWindow();
		auto triangle = component_manager.get_component<Triangle>(1);
		if (window.input.KeyIsDown("Avanzar"))
		{
			triangle->MoveTriangle(1);
			printf("\n estoy Avanzando");
		}

		if (window.input.KeyIsDown("Retroceder"))
		{
			triangle->MoveTriangle(2);
			printf("\n estoy RETROCEDIENDO");
		}

		if (window.input.KeyIsDown("Izq"))
		{
			triangle->MoveTriangle(3);
			printf("\n estoy izq");
		}

		if (window.input.KeyIsDown("Der"))
		{
			triangle->MoveTriangle(4);
			printf("\n estoy der");
		}
		int counter = 0;
		for (auto it = iterator.begin(); it != iterator.last(); ++it) {
		
			int random = rand() % 4;
			if ( counter != 0) {

				if(counter%2 )
				{
					(*it).MoveTriangle(2);
				}
				if (counter % 3)
				{
					(*it).MoveTriangle(3);
				}
				if (counter % 4)
				{
					(*it).MoveTriangle(4);
				}else
				{
					(*it).MoveTriangle(1);
				}
			}
			(*it).DrawTriangle();
			counter++;
		}
		
		//ImGui::ShowDemoWindow();

		window.Render();
	}

	return 0;
}

/*
* Destructor triangulo
* Contructor Movable
* <vector>Get_comoponent_list(componente) (USO DE TEMPLATE)
* Iterador (avanzado)
* 
*/