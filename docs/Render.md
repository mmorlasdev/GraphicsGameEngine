# Render

RenderSystem is the one that generates the programs to be used in the scene. 
>
In the main loop it is in charge of making a prerender of the scene where it will calculate all the lights and once completed it will go through each one of the scene components to render them.

If you want use RenderSystem need include in your file

```cpp
#include "Systems/rendersystem.h"
```

## Basic Functions
```cpp
RenderSystem(Engine& engine);
```
> [!NOTE]
>  Generates the programs to be used in the scene.

```cpp
RenderScene();
```
> [!NOTE]
>  Prerender lights and render every SceneComponent. 
