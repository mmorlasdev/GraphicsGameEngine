# Input

InputSystem is designed to handle keyboard and mouse interactions within a virtual environment. These functions offer a robust framework for detecting and responding to user inputs effectively


All available created inputs are in
```cpp
#include "Input/phisicalinput.hpp"
```

To access the functions of this system is done from engine example:

```cpp
"engine.get_main_window()->input.AddAction".
```

If want to use Input

```cpp
#include "#include "Input/input.hpp"
```

## Basic Functions

```cpp
bool KeyIsPressed(const std::string& name);
```

>[!NOTE]
> Returns if the key is being pressed.

```cpp
bool KeyIsDown(const std::string& name);
```

>[!NOTE]
> Returns if the key has been pressed.

```cpp
bool KeyIsReleased(const std::string& name);
```

>[!NOTE]
> Returns if the key has been realeased.

```cpp
void EraseAction(std::string name);
```

>[!NOTE]
> Erase the action.

```cpp
void AddAction(std::string name, PhisicalInput input);
```

>[!NOTE]
> Create a new Action.

```cpp
void ChangeCursorMode(MouseMode mode);
```

>[!NOTE]
> Changes the current cursor mode to visible or not visible.

```cpp
void ReturnMousePosition(double* posX, double* posY);
```

>[!NOTE]
> Set in the parameter variables the mouse position.
>
```cpp
void SetMousePosition(float screen_width, float screen_height);
```

>[!NOTE]
> Set the mouse position.

> [!CAUTION]
> Be sure to not create actions with the same name.
> The Input update is implemented in window update.

