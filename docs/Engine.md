# Engine
The `Engine` class serves as the core component of the graphics engine, providing essential functionality for managing resources, rendering, and window management.

## Public Methods

>```cpp
> Engine(bool resizable = false, int w = 2040, int h = 1024, std::string name = "KM_Graphics");
>```

>```cpp
> std::shared_ptr<ComponentManager> get_component_manager(): 
>```

Retrieves the ComponentManager instance.
>```cpp
> std::shared_ptr<FrameBuffer> get_frame_buffer():
>```

Retrieves the FrameBuffer instance.
>```cpp
> std::shared_ptr<Window> get_main_window():
>```

Retrieves the main Window instance.
>```cpp
> void set_MainCamera(size_t camera):
>```

Sets the main camera.
>```cpp
> size_t get_MainCamera():
>```

 Retrieves the main camera.
>```cpp
> bool isInit():
>```

Checks if the engine is initialized.
>```cpp
> bool isDone():
>```

 Checks if the engine is done.

## How to use 

### Make Object
```cpp
Engine engine;
```
### App Loop
```cpp
 while (!engine.isDone()) {
   engine.get_main_window()->Update();
   // code
   engine.get_main_window()->Render();
 }
```

### Component Manager 
```cpp
  engine.get_component_manager()->get_component<transform_component>(autoCube.GetObjId());
  auto light_iterator = engine.get_component_manager()->get_iterator<light_cmp>();

```
### Logger
```cpp
    KM_DEBUG("KM_Graphics v{}.{}", 0, 1)
```
