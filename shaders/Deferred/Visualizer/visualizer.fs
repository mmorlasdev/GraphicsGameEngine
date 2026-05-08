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
        uv.y = 1.0 - uv.y; // Invertir Y para que el origen esté abajo a la izquierda

        // Índice de la muestra basado en la coordenada X
        int sampleIndex = int(uv.x * 255.0);
        if (sampleIndex >= 256) sampleIndex = 255; // Prevenir overflow

        // Altura de la barra correspondiente a la muestra
        float barHeight = samples[sampleIndex] *0.5;
        float red = float(sampleIndex) / 128.0;
        float green = 1.0 - float(sampleIndex) / 128.0;
        float blue = 0.5;

        // Colorear las barras
        if (uv.y < barHeight)
        {
            return vec3(red, green, blue) ; // Azul con brillo variable
        }
        else
        {
            return vec3(0.0, 0.0, 0.0); // Fondo negro
        }
    }

    float get_specular(){

        return 1.0;
    }