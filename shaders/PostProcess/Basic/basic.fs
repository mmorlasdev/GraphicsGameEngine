#version 330 core

out vec4 FragColor;  
uniform sampler2D u_texture;
in vec2 TexCoords;

void main()
{
    vec3 tex = texture(u_texture, TexCoords).rgb;
    FragColor = vec4(tex, 1.0);
}