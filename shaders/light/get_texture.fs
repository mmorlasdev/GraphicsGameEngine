  #version 330
  
  uniform sampler2D u_texture_diffuse;
  in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
    vec4 FragPosLightSpace;
} fs_in;

  vec3 GetTexture(){
 // vec2 tmp = vec2(fs_in.TexCoords.x * 4, fs_in.TexCoords.y*4);
    return vec3(texture(u_texture_diffuse, fs_in.TexCoords));
  }