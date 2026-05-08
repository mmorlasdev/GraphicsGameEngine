
#version 330 core
layout (location = 0) in vec3 a_position; // the position variable has attribute position 0
layout(location = 1) in vec3 a_normal;
layout(location = 2) in vec2 a_uv;

uniform mat4 u_p_matrix;
uniform mat4 u_v_matrix;
uniform mat4 u_m_matrix;

out vec3 crntPos;
out vec2 TexCoords;

out vec3 Normal;
void main()
{
    crntPos = vec3( u_m_matrix * vec4(a_position  , 1.0f));
    TexCoords = a_uv;
    Normal =normalize( mat3(transpose(inverse(u_m_matrix))) * a_normal); 
    gl_Position = u_p_matrix * u_v_matrix * vec4(crntPos, 1.0);    
   // gl_Position = vec4(a_position, 1.0);
}         