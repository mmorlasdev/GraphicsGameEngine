
#version 330 core
layout (location = 0) in vec3 a_position; // the position variable has attribute position 0

uniform mat4 u_p_matrix;
uniform mat4 u_v_matrix;
uniform mat4 u_m_matrix;

out vec3 crntPos;
void main()
{
    crntPos = vec3( u_m_matrix * vec4(a_position  , 1.0f));
    gl_Position = u_p_matrix * u_v_matrix * vec4(crntPos, 1.0);    
   
}       