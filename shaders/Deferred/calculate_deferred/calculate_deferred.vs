
#version 330 core
layout(location = 0) in vec3 a_position;
layout(location = 1) in vec3 a_normal;
layout(location = 2) in vec2 a_uv;

uniform mat4 u_p_matrix;
uniform mat4 u_v_matrix;
uniform mat4 u_m_matrix;

out VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} vs_out;

void main() {
    vs_out.FragPos = vec3(u_m_matrix * vec4(a_position, 1.0));
    vs_out.Normal = normalize( mat3(transpose(inverse(u_m_matrix))) * a_normal); 
    vs_out.TexCoords = a_uv;
    gl_Position = u_p_matrix * u_v_matrix * vec4(vs_out.FragPos, 1.0);
}
