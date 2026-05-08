#pragma once
#include <imgui.h>
#include "Core/engine.hpp"
class UIExtension
{
	public:
		static void Objects(Engine& engine);
		static void Details_obj(Engine& engine,size_t id);
		static void Details(Engine& engine, size_t id);
		static void Scene(Engine& engine);
		static void Menu(Engine& engine);
		static void Game(Engine& engine);

	private:
		
	inline static bool show_details = true;
	inline static bool show_objects = true;
};
