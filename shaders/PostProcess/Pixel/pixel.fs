#version 330 core

out vec4 FragColor;  
in vec2 TexCoords;
uniform sampler2D u_texture;

void main() 
{ 
  FragColor = vec4(1.0-texture(u_texture,TexCoords).rgb,1.0);
}