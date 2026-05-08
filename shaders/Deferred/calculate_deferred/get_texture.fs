  #version 330
  
  uniform sampler2D u_texture_diffuse;
  uniform sampler2D u_texture_specular;
  in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
   
} vs_in;

vec3 GetTexture(){

    return vec3(texture(u_texture_diffuse, vs_in.TexCoords));
}

float get_specular(){

    return  texture(u_texture_specular, vs_in.TexCoords).r;
}