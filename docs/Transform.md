# Transform

TransformSystem is responsible for calculating the model matrix of each of the entities in the scene. 
It checks if the Transform Component has a parent and if so it uses the model of the parent to transform the children.


If you want use TrasnformSystem need include in your file

```cpp
#include "Systems/transform_sys.h"
```

## Basic Functions
```cpp
void TransformSystem(Engine *engine) ;
```
> [!NOTE]
> Be sure to do it in the main loop. 
