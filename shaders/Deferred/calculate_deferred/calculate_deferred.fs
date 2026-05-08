#version 330 core

layout (location = 0) out vec3 gPosition;
layout (location = 1) out vec3 gNormal;
layout (location = 2) out vec4 gAlbedoSpec;

in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
} vs_in;

vec3 GetTexture();
float get_specular();

void main()
{
      gPosition = vs_in.FragPos;
      // also store the per-fragment normals into the gbuffer
      gNormal = vs_in.Normal;
      // and the diffuse per-fragment color
      gAlbedoSpec.rgb = GetTexture();
      // store specular intensity in gAlbedoSpec's alpha component
      gAlbedoSpec.a = get_specular();
}