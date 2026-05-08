  #version 330
  
in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} vs_in;

uniform float u_time;
uniform float samples[256];

vec3 GetTexture(){

    vec2 uv = vs_in.TexCoords.xy;
     
    if (uv.y > 0.5)
    {
        uv.y = 1.0 - uv.y;
    }

    int sampleIndex = int(uv.x * 128.0);
    if (sampleIndex >= 128) sampleIndex = 127; // Prevenir overflow

    float magnitude = samples[sampleIndex];
      float wave = sin(uv.y * 20.0 * 2.0) * magnitude;

    float red = uv.y * magnitude;
    float green = 0.5 * magnitude;
    float blue = (1.0 - uv.y) * magnitude;

   vec3 color = vec3(red, green, blue) * wave;

    float intensity = 0.5 + 0.5 * magnitude;
    color *= intensity;
    return color; // Azul con brillo variable
       
}

    float get_specular(){

        return 1.0;
    }