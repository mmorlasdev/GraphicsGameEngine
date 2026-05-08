# Camera
The rendering camera system provides a flexible solution for managing multiple cameras in virtual environments. 
With the ability to create a variety of cameras and switch between them, users have complete control over scene visualization. 
This tool offers a dynamic and adaptable rendering experience suitable for a wide range of applications and projects.


If you want use CameraSystem need include in your file
```cpp
#include "Systems/camera_sys.h"
```

## Clases 
- CameraSystem: Class to make cameras


## Basic Functions
```cpp
	void CreateCamera(glm::vec3 position, float FOVdeg, float NearPlane, float FarPlane);
```
> [!Note]
> Create a new camera

```cpp
	void UpdateCamera();
```
> [!Note]
> Updates view and projection matrix

```cpp
	void UpdateCameraPosition();
```

> [!Note]
> Updates camera position

```cpp
	void cameraCanMove(bool can_move);
```

> [!Note]
> If you pass "true", it prevents any camera from moving with WASD.
>
> In the future, it will be managed to cancel the movement separately for each camera.

```cpp
	void changeSensivity(float sensivity);
```

> [!Note]
> Change sensivity camera

## Camera Atributtes

float FOVdeg: Camera Fov

float nearPlane: Min distance render

float farPlane: Max distance render

float speed: camera movement speed

bool isActivated_:
> [!Note]
> If `isActivated` is enabled, the rendering system will render that camera. Currently,
> a main camera has been created in the engine, which will be visualized in the render.
> However, in the future, multiple cameras will be rendered to display their content as textures.

### Annotations

> [!Tip]
> You can Change camera values in Editor
![Camera Details.](/docs/Images/CameraOptions.png)

> [!CAUTION]
> When you open the editor and click on the options bar, the "camera" option may appear buggy. 
> To display the cameras and their settings, you'll need to click anywhere else in the window and then reopen the option.
> ![Camera Error](/docs/Images/BugCamera.png)
