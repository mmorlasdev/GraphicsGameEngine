  #version 330
  
 in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
    vec4 FragPosLightSpace;
} fs_in;

uniform float u_time;
uniform float samples[255];

  vec3 GetTexture(){

    vec2 uv = gl_fs_in.TexCoords.xy;
    uv.y = 1.0 - uv.y; // Invertir Y para que el origen esté abajo a la izquierda

    // Índice de la muestra basado en la coordenada X
    int sampleIndex = int(uv.x * 255.0);
    if (sampleIndex >= 255) sampleIndex = 254; // Prevenir overflow

    // Altura de la barra correspondiente a la muestra
    float barHeight = samples[sampleIndex];

    // Colorear las barras
    if (uv.y < barHeight)
    {
        return vec4(0.0, 0.5 + 0.5 * barHeight, 1.0, 1.0); // Azul con brillo variable
    }
    else
    {
        return vec4(0.0, 0.0, 0.0, 1.0); // Fondo negro
    }

    
  }
