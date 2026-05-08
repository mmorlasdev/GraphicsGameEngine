#version 330

layout(location = 0) out vec4 fragColor;

in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
    vec4 FragPosLightSpace;
} fs_in;

uniform sampler2D shadowMap;
uniform sampler2D u_texture_specular;
uniform samplerCube shadowCubeMap;

/* ---------- Uniforms Lights -------------*/


struct Light
{
    vec3 attenuation;
    vec3 direction;  
    vec3 color;
    float specular_strength;
    int active_shadows;
    float cut_off;
    float outer_cut_off;
    int type;
    float far_plane;
    vec3 position;
    mat4 light_space_matrix;

};

uniform float u_time;
/*-------------Uniform lights------------*/

uniform Light light;

/*-------------Uniform extras------------*/

uniform vec3 u_camera_position;
uniform int blinn;

/*-------------- Struct extras -------------*/
  struct lights{
    vec3 diffuse;
    vec3 specular;
  };

/*----------------declaracion Funciones-----------------------*/
    vec3 SpotLight(Light light_param,vec3 difText,vec3 specText);
    vec3 PointLight(Light point_light,vec3 difText,vec3 specText);
    vec3 DirectionalLight(Light light_param,vec3 difText,vec3 specText);
    float ShadowCalculation(vec4 fragPosLightSpace);
    float PointShadowCalculation(vec3 fragPos);
    vec3 GetTexture();

      float GtRadians(float grades){
    return grades * 3.14159/180;
  }

void main() {
    
   // vec3 difText = vec3(texture(u_texture_diffuse, fs_in.TexCoords));
    vec3 difText = GetTexture();

    if(difText == vec3(0.0)){
        difText = vec3(1.0);}

   // vec3 specText =  vec3(texture(u_texture_specular, fs_in.TexCoords));
    vec3 specText = vec3(0.1);
    if(specText == vec3(0.0)){
        specText = vec3(1.0);}

    vec3 result;
    if(light.type == 0){
        result = light.specular_strength * light.color * difText;}

    if(light.type == 1){
        result = DirectionalLight(light,difText,specText);}

    if(light.type == 2){
       result = PointLight(light,difText,specText);
       }

    if(light.type == 3){
        result = SpotLight(light,difText,specText);}

    fragColor = vec4(result,1.0); 

}

  lights CalcLights(vec3 lightDir, vec3 color, vec3 difText,vec3 specText ){
  
    vec3 viewDir = normalize(u_camera_position - fs_in.FragPos );
    lights light_param;

    float diff = max(dot(fs_in.Normal, lightDir ),0.0);
    light_param.diffuse = diff * color * difText;

    float spec;

    if(blinn==1)
    {
      vec3 halfwayDir = normalize(lightDir  + viewDir);  
      spec = pow(max(dot(fs_in.Normal, halfwayDir), 0.0), 32.0);
    }
    else
    {
      vec3 reflectDir = reflect(-lightDir ,fs_in.Normal);
      spec = pow(max(dot(viewDir, reflectDir),0.0), 32.0);
    }
    light_param.specular =  spec * specText; 

    return light_param;
  }
/*---------------- Luz Point -----------------------*/

  vec3 PointLight(Light point_light,vec3 difText,vec3 specText){

    vec3 lightDir  = point_light.position - fs_in.FragPos;
    float d = length(lightDir);
    lightDir = normalize(lightDir);
    lights light_ = CalcLights(lightDir, point_light.color,difText,specText);

    float k0 = point_light.attenuation.x; // coeficiente de attenuation constante
    float k1 = point_light.attenuation.y; // coeficiente de attenuation lineal
    float k2 = point_light.attenuation.z;

    float attenuationAmount = 1.0 / (k0 + (k1*d) + k2* (d*d));

    light_.diffuse *= attenuationAmount ;
    light_.specular *= attenuationAmount;
    vec3 lighting = vec3(0.0);
     float shadow = 0.0f;
    if(point_light.active_shadows == 1){
        shadow = PointShadowCalculation(fs_in.FragPos); 
    }
    lighting = ((1.0 - shadow) * ( light_.diffuse + (light_.specular * point_light.specular_strength)));

    return lighting;

}

vec3 gridSamplingDisk[20] = vec3[]
(
   vec3(1, 1,  1), vec3( 1, -1,  1), vec3(-1, -1,  1), vec3(-1, 1,  1), 
   vec3(1, 1, -1), vec3( 1, -1, -1), vec3(-1, -1, -1), vec3(-1, 1, -1),
   vec3(1, 1,  0), vec3( 1, -1,  0), vec3(-1, -1,  0), vec3(-1, 1,  0),
   vec3(1, 0,  1), vec3(-1,  0,  1), vec3( 1,  0, -1), vec3(-1, 0, -1),
   vec3(0, 1,  1), vec3( 0, -1,  1), vec3( 0, -1, -1), vec3( 0, 1, -1)
);
float PointShadowCalculation(vec3 fragPos)
{
    vec3 fragToLight = fragPos - light.position; 
    float currentDepth = length(fragToLight);

    float shadow = 0.0;
    float bias = 0.7;
    int samples = 20;
    float viewDistance = length(u_camera_position - fragPos);
    float diskRadius = (1.0 + (viewDistance / light.far_plane)) / 250.0;
    for(int i = 0; i < samples; ++i)
    {
        float closestDepth = texture(shadowCubeMap, fragToLight + gridSamplingDisk[i] * diskRadius).r;
        closestDepth *= light.far_plane;   // undo mapping [0;1]
        if(currentDepth - bias > closestDepth)
            shadow += 1.0;
    }
    shadow /= float(samples);
        
    return shadow;
}

/*---------------- Luz Spot -----------------------*/


  vec3 SpotLight(Light spot_light,vec3 difText,vec3 specText){

    vec3 lightDir  = normalize(spot_light.position - fs_in.FragPos);
    float cut_off = cos(GtRadians(spot_light.cut_off));
    float outer_cut_off = cos(GtRadians(spot_light.outer_cut_off ));
    lights light_ = CalcLights(lightDir, spot_light.color,difText,specText);

    float d = length(spot_light.position - fs_in.FragPos);

    float k0 = spot_light.attenuation.x; // coeficiente de attenuation constante
    float k1 = spot_light.attenuation.y; // coeficiente de attenuation lineal
    float k2 = spot_light.attenuation.z; // coeficiente de attenuation cuadratico

    float attenuationAmount = 1.0 / (k0 + (k1*d) + k2* (d*d));
    light_.diffuse *= attenuationAmount ;
    light_.specular *= attenuationAmount;
    float theta = dot(-lightDir,normalize(spot_light.direction));//0.5
  
    float epsilon = (cut_off - outer_cut_off); // 0.9978 - 0.953 / 
    float intensity = clamp((theta - outer_cut_off) / epsilon, 0.0, 1.0); //  0.5 - 0.953 / 0.9978 - 0.953
    light_.diffuse  *= intensity;
    light_.specular *= intensity;
    vec3 lighting = vec3(0.0);

    if(spot_light.active_shadows == 1){
      float shadow = ShadowCalculation(fs_in.FragPosLightSpace);
      lighting =  ((1.0 - shadow) * (light_.diffuse + (light_.specular * spot_light.specular_strength)));   

    }else{
       lighting =  light_.diffuse + (light_.specular * spot_light.specular_strength);  
    }
    return lighting ;
      
  }
  
/*---------------- Luz Direccional -----------------------*/

vec3 DirectionalLight(Light light_param ,vec3 difText,vec3 specText ){
    
    vec3 normal = normalize(fs_in.Normal);
    vec3 lightDir = normalize(-light_param.direction);
    float diff = max(dot(normal,lightDir),0.0);
   
    vec3 diffuse = diff * light_param.color * difText;
    
    vec3 viewDir = normalize(u_camera_position - fs_in.FragPos);
    float spec = 0.0;

    if(blinn==1)
    {
        vec3 halfwayDir = normalize(lightDir + viewDir);  
        spec = pow(max(dot(normal, halfwayDir), 0.0), 16.0);
    }
    else
    {
        vec3 reflectDir = reflect(-lightDir,normal);
        spec = pow(max( dot(viewDir, reflectDir),0.0), 8.0);
    }

    vec3 lighting = vec3(0.0);
    vec3 specular = light_param.specular_strength * spec * light_param.color * specText; 

    if(light_param.active_shadows == 1){
        float shadow = ShadowCalculation(fs_in.FragPosLightSpace);
        lighting =  ((1.0 - shadow) * (diffuse + specular));   
    }else{
       lighting =  diffuse + specular;    
    }
    return lighting ;
}

float ShadowCalculation(vec4 fragPosLightSpace)
{
    // perform perspective divide
    vec3 projCoords = fragPosLightSpace.xyz / fragPosLightSpace.w;

    // transform to [0,1] range
    projCoords = (projCoords * 0.5 + 0.5);

    if (projCoords.x >= 1.0 || projCoords.x <= 0.0 ||
        projCoords.y >= 1.0 || projCoords.y <= 0.0){
        return -1.0;
    }

    float closestDepth = texture(shadowMap, projCoords.xy).r;
    
    float currentDepth = projCoords.z;  
    vec3 normal = normalize(fs_in.Normal);
    vec3 lightDir = normalize(light.position - fs_in.FragPos);

 //   float bias = max(0.05 * (1.0 - dot(normal, lightDir)), 0.005);
   float bias = 0.005;

    float shadow = 0.0;
    vec2 texelSize = 1.0 / textureSize(shadowMap, 0);
     for(int x = -1; x <= 1; ++x)
    {
        for(int y = -1; y <= 1; ++y)
        {
            float pcfDepth = texture(shadowMap, projCoords.xy + vec2(x, y) * texelSize).r;
            shadow += currentDepth - bias > pcfDepth  ? 1.0 : 0.0;
        }
    }
    shadow /= 11.0;
    if(projCoords.z > 1.0)
        shadow = 0.0;
    return shadow;
}