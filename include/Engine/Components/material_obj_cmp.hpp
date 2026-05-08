#pragma once
#include <memory>
#include <vector>
#include <string>
#include "Renderer/program.hpp"
#include "./Renderer/texture.hpp"
#include "Core/basic_sources.hpp"
#include <variant>

enum class material_type
{
	DEFAULT,
	SHADER
};

struct shader_cmp
{
	std::string name;
	EUniformType type;

	union
	{
		float float_value;
		int int_value;
		unsigned int uint_value;

	};
	
};


struct material_cmp
{

	std::vector<Texture>  textures_;
	std::vector <shader_cmp> comp;
	material_type type = material_type::DEFAULT;
	std::shared_ptr<Program> program_forward  = Basic_Source::base_shader;
	std::shared_ptr<Program> program_deferred = Basic_Source::base_deferred;

	material_cmp(material_cmp&& other) noexcept {
		std::swap(textures_, other.textures_);
		std::swap(type, other.type);
		std::swap(comp, other.comp);
		std::swap(program_forward, other.program_forward);
		std::swap(program_deferred, other.program_deferred);
	}
	material_cmp() {
		program_forward = Basic_Source::base_shader;
		program_deferred = Basic_Source::base_deferred;
		type = material_type::DEFAULT;
	};

	material_cmp& operator=(material_cmp&& other) noexcept {
		if (this != &other)
		{
			textures_ = other.textures_;
			type = other.type;
			comp = other.comp;
			program_forward = other.program_forward;
			program_deferred = other.program_deferred;
		}
		return *this;
	}
	
};
