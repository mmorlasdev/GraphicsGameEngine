# Lights

A lighting system has been developed that combines the Phong and Blinn-Phong models, 
two widely used techniques in computer graphics.
This combination provides a simple and effective solution for simulating realistic lighting effects in virtual environments. 
In this context, we will explore how this system delivers impressive visual results with an accessible implementation for various projects and applications.


If you want use PhongSystem need include in your file

```cpp
#include "Systems/phongsystem.h"
```

## Clases 
- Attenuation: This is an enum class created to indicate light attenuation depending on distance.

- PhongSystem : This is the class used to create lights in the scene.
## Basic Functions
### Point Light
```cpp
	void CreatePointLight(glm::vec3 position, glm::vec3 atenuation, glm::vec3 color, float specular_strength);
```

### Spot Light
```cpp
	void CreateSpotLight(glm::vec3 position, glm::vec3 atenuation, glm::vec3 direction, glm::vec3 color,
						float cut_off, float outer_cut_off, float specular_strength);
```

### Directional Light
```cpp
	void CreateDirectionalLight(glm::vec3 direction, glm::vec4 color, float specular_strength);
```

### Ambient Light
```cpp
	void CreateAmbientLight(float ambient_strength, glm::vec4 color);
```

> [!CAUTION]
> If you select the light in the editor, the attenuation will change. This is due to the ImGui attenuation list. We plan to address this issue in the future.
> 
> It is `highly recommended` to create the ambient and directional lights first, before adding point or spot lights. 
> This is because the render system may display them incorrectly if not created in the correct order.

