# ECS

Ecs is the system that is in charge of having all the components of each entity
To access it is from:
```cpp
engine.get_component_manager()
```
If you want use ECS need include in your file

```cpp
#include "Core/engine.hpp"
```

## Basic Functions
```cpp
template<typename T> void add_component_class()
```
> [!IMPORTANT]
>  To use the add component, the structure must already exist, it must have the movable constructor and = operator.
```cpp
struct myStruct{
	myStruct() = default;
	myStruct(myStruct&& other) noexcept {
	}
	myStruct& operator=(myStruct&& other) noexcept {
};
component_manager->add_component_class<myStruct>();
```

```cpp
template<typename componentType> componentType* get_component(size_t e);
```
> [!NOTE]
>  This will return the component passed by template.

```cpp
template<typename componentType> void set_component(size_t e, componentType& ct);
```
> [!NOTE]
>  This will set the component in the entity passed by parameter to the component passed in..


```cpp
template<typename componentType> component_list_iterator<componentType> get_iterator();
```
> [!NOTE]
>  It will return an iterator containing all the components that contain the passed component.
Example:
```cpp
auto iterator = engine->get_component_manager()->get_iterator<transform_component>();

for (auto it = iterator.begin(); it != iterator.last(); ++it) {
    if(it.isValid())
    {
        auto position = (*it).position;
        auto scale = (*it).scale;
        auto rotation = (*it).rotation;

        glm::mat4 tmp = glm::identity<glm::mat4>();
        tmp = glm::scale(tmp, scale);
        tmp = glm::rotate(tmp, rotation.x * to_rad, glm::vec3(1.0f, 0.0f, 0.0f));
        tmp = glm::rotate(tmp, rotation.y * to_rad, glm::vec3(0.0f, 1.0f, 0.0f));
        tmp = glm::rotate(tmp, rotation.z * to_rad, glm::vec3(0.0f, 0.0f, 1.0f));
        tmp = glm::translate(tmp, position);       
    }
}
```
```cpp
size_t new_entity(bool isSceneObject = false,const std::string objectname="",  KObjectType type = KObjectType::none);
```
> [!NOTE]
>  Allows you to create a new entity. We will pass if we want it to be a SceneObject and if so also a name and the type of SceneObject.



