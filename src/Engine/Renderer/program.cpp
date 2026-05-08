#include "Renderer/program.hpp"
#include <fstream>
#include <map>
#include <Managment/log.hpp>

Program::~Program()
{
	if (can_delete) {
		if (glIsProgram(id)) {
			glDeleteProgram(id);
		}
		
		//KM_INFO("Program Deleted")
	}
}
Program::Program(Program&& other) noexcept
{
	this->can_delete = true;
	this->id = other.id;
	other.can_delete = false;
	other.id = 0;
}

Program& Program::operator=(Program&& other) noexcept
{
	if (this != &other)
	{
		can_delete = other.can_delete;
		id = other.id;
	}
	return *this;
}

Program::Program()
{
	id = glCreateProgram();
	can_delete = true;
}
std::string get_file_extension(const std::string& filename) {

	size_t dot_pos = filename.find_last_of('.');
	return (dot_pos != std::string::npos) ? filename.substr(dot_pos + 1) : "";
}
std::optional<Program> Program::make(const char* fragment_shader, const char* vertex_shader)
{
	Program prog;
	Shader fragment(ShaderType::kFragmentShader, fragment_shader);
	
	if (!fragment.compile()) {
		KM_ERROR("Fragment not compiled")
		return std::nullopt;
	}
	
	Shader vertex(ShaderType::kVertexShader, vertex_shader);

	if (!vertex.compile()) {
		KM_ERROR("Vertex not compiled")
		return std::nullopt;
	}

	prog.attach(&fragment);
	prog.attach(&vertex);

	if (!prog.link()) {

		return std::nullopt;
	}
	return std::move(prog);
}
struct shader_cmp
{
	std::string name;
	ShaderType type;
	shader_cmp(std::string name, ShaderType type)
	{
		this->name = name;
		this->type = type;
	};
};

std::optional<Program> Program::make(const std::string& shaders)
{
	int counter = 0;
	Program prog;
	std::ifstream file(shaders.c_str());
	if (!file.is_open()) {
		KM_ERROR("file not found")
			return std::nullopt;
	}
	
	std::map<int,shader_cmp> shader_files;

	std::string line;

	while (std::getline(file, line)) {

		std::string extension = get_file_extension(line);
		if (extension == "frag" || extension == "fs")
		{
			shader_cmp shader(line, ShaderType::kFragmentShader);
			shader_files.insert(std::make_pair(counter, shader));
			counter++;
		}
		else if (extension == "vert" || extension == "vs")
		{
			shader_cmp shader(line, ShaderType::kVertexShader);
			shader_files.insert(std::make_pair(counter, shader));
			counter++;
		}
		else if (extension == "geo" || extension == "gs")
		{
			shader_cmp shader(line, ShaderType::kGeometryShader);
			shader_files.insert(std::make_pair(counter, shader));
			counter++;
		}
		else
		{
				KM_ERROR("Unknown extension")
				return std::nullopt;
		}
	}

	file.close();
	for(auto shader:shader_files)
	{
		if(shader.second.type==ShaderType::kFragmentShader)
		{
			Shader fragment(ShaderType::kFragmentShader, shader.second.name.c_str());
			if (!fragment.compile()) {
				KM_ERROR("Fragment not compiled")
					return std::nullopt;
			}

			prog.attach(&fragment);

		}else if(shader.second.type == ShaderType::kVertexShader)
		{
			Shader vertex(ShaderType::kVertexShader, shader.second.name.c_str());

			if (!vertex.compile()) {
				KM_ERROR("Vertex not compiled")
					return std::nullopt;
			}
			prog.attach(&vertex);

		}
		else if (shader.second.type == ShaderType::kGeometryShader)
		{
			Shader vertex(ShaderType::kGeometryShader, shader.second.name.c_str());

			if (!vertex.compile()) {
				KM_ERROR("Geometry not compiled")
					return std::nullopt;
			}
			prog.attach(&vertex);

		}
	}

	if (!prog.link()) {

		return std::nullopt;
	}
	return std::move(prog);
}

void Program::use() const
{
	glUseProgram(id);
}

int Program::GetAttributeLocation(const char* name) const
{
	return glGetAttribLocation(id, name);
}

int Program::GetUniformLocation(const char* name) const
{
	return glGetUniformLocation(id, name);
}

void Program::SetUniformValue(const int uniform_pos, const EUniformType uniform_type, const float* number) const
{
	if (number != nullptr) {

		switch (uniform_type)
		{
		
			case T_FLOAT_1: glUniform1f(uniform_pos, number[0]); break;
			case T_FLOAT_2: glUniform2f(uniform_pos, number[0], number[1]); break;
			case T_FLOAT_3: glUniform3f(uniform_pos, number[0], number[1], number[2]); break;
			case T_FLOAT_4: glUniform4f(uniform_pos, number[0], number[1], number[2], number[3]); break;
			case T_MAT_2x2: glUniformMatrix2fv(uniform_pos, 1, false, number); break;
			case T_MAT_3x3: glUniformMatrix3fv(uniform_pos, 1, false, number); break;
			case T_MAT_4x4: glUniformMatrix4fv(uniform_pos, 1, false, number); break;
			default:
				break;
		}
	}
}

void Program::SetUniformValue(const int uniform_pos, const EUniformType uniform_type, const int* number) const
{
	switch (uniform_type)
	{
	case T_INT_1: glUniform1i(uniform_pos, number[0]); break;
	case T_INT_2: glUniform2i(uniform_pos, number[0], number[1]); break;
	case T_INT_3: glUniform3i(uniform_pos, number[0], number[1], number[2]); break;
	case T_INT_4: glUniform4i(uniform_pos, number[0], number[1], number[2], number[3]); break;
	default:
		break;
	}
}

void Program::SetUniformValue(const int uniform_pos, const EUniformType uniform_type, const unsigned int* number) const
{
	switch (uniform_type)
	{
	case T_UINT_1: glUniform1ui(uniform_pos, number[0]); break;
	case T_UINT_2: glUniform2ui(uniform_pos, number[0], number[1]); break;
	case T_UINT_3: glUniform3ui(uniform_pos, number[0], number[1], number[2]); break;
	case T_UINT_4: glUniform4ui(uniform_pos, number[0], number[1], number[2], number[3]); break;
	default:
		break;
	}
}

void Program::attach(const Shader *shader) const
{
	glAttachShader(id, shader->GetInternalId());
}

bool Program::link() const
{
	glLinkProgram(id);
	char errorlog[1024];
	GLint program_linked;
	glGetProgramiv(id, GL_LINK_STATUS, &program_linked);

	if (program_linked != GL_TRUE) {
		GLsizei log_length = 0;
		glGetProgramInfoLog(id, 1024, &log_length, errorlog);
		KM_ERROR("Error linking program : {}", errorlog)
		return false;
	}
	KM_INFO("Program linked")
	return true;
}
