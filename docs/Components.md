# Components

In the ecs you can add components, these will give properties to the entity to which they are attached.


## Basic Functions
### Camera Component

We have variables that are set by the CameraSystem such as: "view, projection, Orientation," and so on.
But others can be used to change camera settings such as: "FOVdeg, nearPlane, farPlane, speed,isActivaded".

Example of how to change some of these:

```c++
camera_component* tmpCam = engine.get_component_manager()->get_component<camera_component>(cameraEntity);
tmpCam->FOVdeg = 90.0f;
```

If you want use Camera Component need include in your file
```c++
#include "Components/camera_cmp.hpp"
```
### Light Component
This component gives the light property to an enitity, it is used in the PhongSystem.

It also has an enum to determine what type of light it will be and will change the properties uploaded to the shader.

```c++
KLightType::AMBIENT, KLightType::DIRECTIONAL, KLightType::POINT, KLightType::SPOT
```

If you want use Light Component need include in your file
```c++
#include "Components/light_cmp.hpp"
```

### Material Component
This component gives the material property to an entity, it is used in the ObjSystem.

Within this component there is a vector of Textures which will be used for the entity, you will need to add the new textures to the vector.


If you want use Material Component need include in your file
```c++
#include "Components/material_obj_cmp.hpp"
```

### Render Component
This component contains the mesh to be used by the entity.

If you want use Render Component need include in your file
```c++
#include "Components/render_cmp.hpp"
```

### Scene Component
This component is responsible for the entity passing through the scene rendering.
If the type is None, it will appear in the interface as a single object, if it is Parent, a checkbox will appear underneath that will allow to see the children, if it is children it will be put inside the checkbox. 
If you want use Scene Component need include in your file
```c++
#include "Components/scene_object_cmp.hpp"
```
### Transform Component
This component allows the entity to have the basic transformations, position, rotation and scaling.
It also has an identifier to know which is its parent in the scene. In this way the transform system will be in charge of calculating the model with respect to the parent.
If you want use Transform Component need include in your file
```c++
#include "Components/transform_cmp.hpp"
```
