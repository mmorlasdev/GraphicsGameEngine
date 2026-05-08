# 3PVG_Motores_Enrique_Tarin_MARC_MORLAS
## Description
This is **KM version 1.0**.

## Dependencies
### Install Python 
[Python 3.11](https://www.python.org/downloads/release/python-3118/)
### Install Conan
```
  pip install conan==1.6.1
```
### Install CMake
```
pip install cmake
```

### Create the lib from the Engine 
```
  First, copy the file 3PVG_Motores_Enrique_Tarin_Marc_Morlas\tools\compile\premake5.lua and paste it in  3PVG_Motores_Enrique_Tarin_Marc_Morlas\tools.
  Execute `compile_vs2019.bat` or `compile_vs2022.bat` to generate the project solution.
  Left click in the project and complile the Engine  
```
>[!IMPORTANT]
> This is not necessary if you already have the lib in : 3PVG_Motores_Enrique_Tarin_Marc_Morlas\lib.
>
### Use the project with the Engine linked 
```
  First, copy the file 3PVG_Motores_Enrique_Tarin_Marc_Morlas\tools\lib\premake5.lua and paste it in  3PVG_Motores_Enrique_Tarin_Marc_Morlas\tools.
  Execute `compile_vs2019.bat` or `compile_vs2022.bat` to generate the project solution.
  Establish the main project NOT THE ENGINE
  Play the editor int the configuration deasired "Debug" "Realease" or "RelWithDebInfo"  
```

### Use the raw project  
```
  First, copy the file 3PVG_Motores_Enrique_Tarin_Marc_Morlas\tools\base\premake5.lua and paste it in  3PVG_Motores_Enrique_Tarin_Marc_Morlas\tools.
  Execute `compile_vs2019.bat` or `compile_vs2022.bat` to generate the project solution.
  Establish the main project NOT THE ENGINE
  Play the editor int the configuration deasired "Debug" "Realease" or "RelWithDebInfo"  
```


>[!IMPORTANT]
> Open the folder `3PVG_Motores_Enrique_Tarin_Marc_Morlas`.
>
> Open the folder `3PVG_Motores_Enrique_Tarin_Marc_Morlas\tools`.
>
> Execute `3PVG_Motores_Enrique_Tarin_Marc_Morlas\tools\build_deps.bat`.
>
> Once `build_deps.bat` has finished, execute `compile_vs2019.bat` or `compile_vs2022.bat` to generate the project solution.

> [!TIP]
>
> To access the solution, run `3PVG_Motores_Enrique_Tarin_Marc_Morlas\build\KM_Graphics.sln` with **Visual Studio 2019/2022**
>
> Select the solution and **"Set as Startup Project"** with a right-click
>
> To run it, click on the **"Start Debugging"** button.

> [!CAUTION]
> We have an issue where the first time you open the engine, all windows are collapsed to a small size.
The only thing that needs to be done is to resize each window and place it wherever desired.
> 
> The scene window can be detached from the GLFW window, but it will only capture input within it.

![Scene Error](/docs/Images/ImguiSceneError.png)
![Scene Fix](/docs/Images/scenefix.png)

## Tools

- Conan.
- Premake.
- CMake
## KM_Engine Tutorials

- [Camera tutorial](/docs/Camera.md)
- [Input tutorial](/docs/Input.md)
- [Lights tutorial](/docs/Lights.md)
- [Object tutorial](/docs/Object.md)
- [Texture tutorial](/docs/Texture.md)
- [Engine tutorial](/docs/Engine.md)
- [Components tutorial](/docs/Components.md)
- [Transform tutorial](/docs/Transform.md)
- [ECS tutorial](/docs/ECS.md)
- [RenderSystem tutorial](/docs/Render.md)
- [Logger tutorial](/docs/Logger.md)



