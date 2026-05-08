# Obj

ObjSystem facilitates the integration of objects into virtual environments efficiently and effectively, enabling impressive visual results with minimal implementation effort.

If the system detects that the desired object is subdivided into more than one mesh it will separate them and upload them to the ECS as distinct entities for user manipulation.

If it detects that it has materials linked to the object it will automatically load them in each of the corresponding meshes.

The system will generate UVs and normals by default if you do not have them.


If you want use ObjSystem need include in your file

```cpp
#include "Systems/obj_sys.h"
```

## Basic Functions
```cpp
ObjSystem(std::string& path, Engine& engine,std::string name="Object");
```
```cpp
size_t GetObjId();
```

> [!CAUTION]
> Be sure to type the corresponding path plus the file suffix.
> 
> It is `highly recommended` to name the object correctly as it will be the identifier in the Imgui interface. 
