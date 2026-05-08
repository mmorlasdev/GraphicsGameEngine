#include "Renderer/shader.hpp"
#include "Managment/log.hpp"
#include <cstdio>
STFile Shader::ReadFile(const char* src) {
	STFile file = { nullptr, 0 };
	FILE* f;
	if (fopen_s(&f, src, "rb") != 0) {
		KM_ERROR("Couldn't open the src file");
	}
	else {
		fseek(f, 0, SEEK_END);
		file.size = ftell(f);
		fseek(f, 0, SEEK_SET);
		file.buffer = new char[file.size + 1];
		fread(file.buffer, 1, file.size, f);
		file.buffer[file.size] = '\0';
		fclose(f);
	}
	return file;
}
Shader::Shader(const ShaderType Type, const char* source) {
	const STFile tmp = ReadFile(source);
	compiled_ = false;
	id_ = 0;
	type_ = ShaderType::none;
	switch (Type)
	{
	case ShaderType::kVertexShader:
		id_ = glCreateShader(GL_VERTEX_SHADER);
		break;

	case ShaderType::kFragmentShader:
		id_ = glCreateShader(GL_FRAGMENT_SHADER);
		break;

	case ShaderType::kGeometryShader:
		id_ = glCreateShader(GL_GEOMETRY_SHADER);
		break;
	case ShaderType::none:
		KM_ERROR("Type don't exist")
		break;
	}
	
	type_ = Type;
	glShaderSource(id_, 1, &tmp.buffer , (const GLint*)(&tmp.size));
	
	if (!glIsShader(id_))
	{
		KM_ERROR("Shader don't created")
	}
}

Shader::Shader(const Shader& other)
{
	compiled_ = other.compiled_;
	id_ = other.id_;
	type_ = other.type_;

}

Shader::Shader(Shader&& other)
{
	compiled_ = other.compiled_;
	id_ = other.id_;
	type_ = other.type_;
	other.compiled_ = false;
	other.id_ = 0;
	other.type_ = ShaderType::none;
}

bool Shader::compile() {
	GLint compileStatus;
	glCompileShader(id_);
	glGetShaderiv(id_, GL_COMPILE_STATUS, &compileStatus);

	if (compileStatus != GL_TRUE) {
		GLsizei logLength = 0;
		glGetShaderiv(id_, GL_INFO_LOG_LENGTH, &logLength);
		if (logLength > 0)
		{
			std::vector<GLchar> log(logLength);
			glGetShaderInfoLog(id_, logLength, &logLength, log.data());
			KM_ERROR("ERROR COMPILING SHADER: {}", log.data())

		}else
		{
			KM_ERROR("ERROR COMPILING SHADER: Unknown error")
		}
	}
	else
	{
		KM_INFO("Shader compiled")
		compiled_ = true;
	}
	return compiled_;
}

bool Shader::IsCompiled() const{
	return compiled_;
}

ShaderType Shader::type() const {
	return type_;
}

GLuint Shader::GetInternalId()const {
	return id_;
}

Shader::~Shader() {
	if (compiled_ && glIsShader(id_)) {
		glDeleteShader(id_);
		KM_INFO("Shader destructor: Shader {} deleted", id_)
	}
	else {
		KM_WARNING("Shader destructor: Invalid shader ID")
	}
}