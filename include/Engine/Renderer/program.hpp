#pragma once
#include <GL/glew.h>
#include "shader.hpp"
#include <optional>
#include <string>

enum EUniformType {
	T_FLOAT_1 = 0,
	T_FLOAT_2,
	T_FLOAT_3,
	T_FLOAT_4,
	T_MAT_2x2,
	T_MAT_3x3,
	T_MAT_4x4,
	T_INT_1,
	T_INT_2,
	T_INT_3,
	T_INT_4,
	T_UINT_1,
	T_UINT_2,
	T_UINT_3,
	T_UINT_4,
};

class Program	
{
public:
	~Program();
	static std::optional <Program> make(const std::string& shaders);
	static std::optional<Program> make(const char* fragment_shader, const char* vertex_shader);
	void use() const;

	int GetAttributeLocation(const char* name) const;
	int GetUniformLocation(const char* name) const;

	void SetUniformValue(const int uniform_pos, const EUniformType uniform_type, const float* number) const;
	void SetUniformValue(const int uniform_pos, const EUniformType uniform_type, const int* number) const;
	void SetUniformValue(const int uniform_pos, const EUniformType uniform_type, const unsigned int* number) const;
	Program(Program&& other) noexcept;
	Program& operator=(Program&& other) noexcept;

private:

	Program();
	void attach(const Shader *shader) const ;
	bool link() const;
	bool can_delete;
public:
	GLuint id;
};