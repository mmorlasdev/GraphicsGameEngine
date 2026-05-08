  #version 330
  
 in VS_OUT {
    vec3 FragPos;
    vec3 Normal;
    vec2 TexCoords;
    vec4 FragPosLightSpace;
} fs_in;
 
uniform float u_time;

uniform vec2 u_resolution;
  vec3 GetTexture(){


   vec2 st = fs_in.TexCoords.xy/vec2(2) ;

   //st =  normalize(st);
   //st.x *= fs_in.TexCoords.x /fs_in.TexCoords.y;
 vec3 color = vec3(.0);

    // Cell positions
    vec2 point[5];
    point[0] = vec2(0.25,0.25);
    //point[1] = vec2(0.60,0.07);
    //point[2] = vec2(0.28,0.64);
   // point[3] =  vec2(0.31,0.26);
   // point[4] = vec2(1.0,1.0);

    float m_dist = 1.;  // minimum distance
    vec2 m_point;        // minimum position

    // Iterate through the points positions
    for (int i = 0; i < 1; i++) {
        float dist = distance(st, point[i]);
        if ( dist < m_dist ) {
            // Keep the closer distance
            m_dist = dist;

            // Kepp the position of the closer point
            m_point = point[i];
        }
    }

    // Add distance field to closest point center
    color += m_dist*2.;

    // tint acording the closest point position
    color.rg = m_point;

    // Show isolines
    color -= abs(sin(80.0*m_dist * u_time))*0.462;

    // Draw point center
    //color += 1.-step(.02, m_dist);


   return color;
    
  }
