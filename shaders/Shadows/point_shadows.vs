#version 330 core
layout (location = 0) in vec3 a_position;

uniform mat4 u_m_matrix;

void main()
{
    gl_Position = u_m_matrix * vec4(a_position, 1.0);
}  