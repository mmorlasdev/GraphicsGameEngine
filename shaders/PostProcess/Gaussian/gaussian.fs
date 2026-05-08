#version 330 core

out vec4 FragColor;  
in vec2 TexCoords;
uniform sampler2D u_texture;

uniform float rt_w; // render target width
uniform float rt_h; // render target height


float step_w = 1.0/rt_w;
float step_h = 1.0/rt_h;

#define KERNEL_SIZE 9

// Gaussian kernel
// 1 2 1
// 2 4 2
// 1 2 1	
 uniform float kernel[9];  
       
        

 vec2 offset[9];


void main() 
{ 


    offset[0]= vec2(-step_w, step_h);
    offset[1]= vec2(0.0, step_h);
    offset[2]= vec2(step_w, step_h);
    offset[3]= vec2(-step_w, 0.0);
    offset[4]= vec2(0.0, 0.0);
    offset[5]= vec2(step_w,0.0);
    offset[6]= vec2(-step_w, -step_h);
    offset[7]= vec2(0.0, -step_h);
    offset[8]= vec2(step_w, -step_h) ;

    vec3 color = vec3(0.0f);
    for(int i = 0; i < 9; i++)
        color += vec3(texture(u_texture, TexCoords.st + offset[i])) * kernel[i];
    FragColor = vec4(color, 1.0f);

}