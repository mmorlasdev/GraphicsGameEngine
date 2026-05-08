  #version 330
  
in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} vs_in;

uniform float u_time;


float hash12(vec2 p)
{
    vec3 p3  = fract(vec3(p.xyx) * .1031);
    p3 += dot(p3, p3.yzx + 33.33);
    return fract((p3.x + p3.y) * p3.z);
}

float noise (in vec2 st) {
    vec2 i = floor(st);
    vec2 f = fract(st);

    // Four corners in 2D of a tile
    float a = hash12(i);
    float b = hash12(i + vec2(1.0, 0.0));
    float c = hash12(i + vec2(0.0, 1.0));
    float d = hash12(i + vec2(1.0, 1.0));

    vec2 u = f * f * (3.0 - 2.0 * f);

    return mix(a, b, u.x) +
            (c - a)* u.y * (1.0 - u.x) +
            (d - b) * u.x * u.y;
}

#define OCTAVES 6
float fbm (in vec2 st) {
    // Initial values
    float value = 0.0;
    float amplitude = .5;
    float frequency = 0.;
    //
    // Loop of octaves
    for (int i = 0; i < OCTAVES; i++) {
        value += amplitude * abs(noise(st));
        st *= 2.;
        amplitude *= .5;
    }
    return value;
}

vec3 gradiant (in vec3 col1, in vec3 col2, in float x) {
    return (col2 * x) + col1;
}


vec3 GetTexture()
{
    // Normalized pixel coordinates (from 0 to 1)
    vec2 uv = vs_in.TexCoords/vs_in.TexCoords.xy;
    
    // Distance between center and uv
    float dist = distance(uv, vec2(.5));

    // Time varying pixel color
    vec3 col = vec3(gradiant(vec3(1.,0.341,0.2), vec3(0.992,0.816,0.09), fbm(uv*10.*fbm(uv*6.43+sin(u_time*.4))*fbm(uv*1.23+cos(u_time*.7)))*fbm(uv*13.72+sin(u_time*2.14*fbm(uv*.0033)))));

    // Output to screen
    return col;
}

    float get_specular(){

        return 1.0;
    }