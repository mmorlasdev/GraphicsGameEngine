# Texture

Texture creates a texture by taking the file passed by the path. First you have to pass the name of the file and in the second parameter the directory where the file is located.

To set a texture you must then specify the type of texture, e.g. "TextureType::texture_diffuse".

Then you will have to put it in the texture vector that has the object's material.

If you want use Texture need include in your file
```cpp
#include "#include "Renderer/texture.hpp"
```

## Basic Functions
```cpp
Texture(const char* path, const std::string& directory);
```


> [!CAUTION]
> If an untextured object has been created and you have not given it a texture, the last upload will be used.
