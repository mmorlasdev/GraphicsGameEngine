
#pragma once
#include <GL/glew.h>

enum class ShaderType
{
	none = 0,
	kVertexShader = 1,
	kFragmentShader = 2,
	kGeometryShader= 3
};

struct STFile
{
	char* buffer;
	int size;
};

class Shader
{
public:

	bool compile();
	bool IsCompiled() const;

	ShaderType type() const;
	GLuint GetInternalId()const;
	STFile ReadFile(const char* src);

	Shader(const ShaderType Type, const char*);
	Shader(const Shader& other);
	Shader(Shader&& other);
	~Shader();

private:
	GLuint id_;
	ShaderType type_;
	bool compiled_;
};

