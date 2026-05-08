
#version 330 core
layout(location = 0) in vec3 a_position;
layout(location = 1) in vec3 a_normal;
layout(location = 2) in vec2 a_uv;

uniform mat4 u_p_matrix;
uniform mat4 u_v_matrix;
uniform mat4 u_m_matrix;

out vec2 TexCoords;

void main()
{
    //vec3 position = vec3( u_m_matrix * vec4(a_position  , 1.0f));
    TexCoords = a_uv;
    gl_Position = vec4(a_position, 1.0);    

}       