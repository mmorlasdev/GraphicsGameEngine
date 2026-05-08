# Logger
This repository provides logging macros for use with the spdlog logging library. 
These macros simplify logging operations and improve code readability by providing concise ways to log messages at different severity levels.

if you want use need include :
```cpp
#include <Managment/log.hpp>
```

## Usage

```cpp
KM_TRACE("This is a trace message {} ",1);
```

```cpp
KM_DEBUG("This is a debug message {} ",1);
```
```cpp
KM_ERROR("This is a error message {} ",1);
```
```cpp
KM_INFO("This is a info message {} ",1);

```
```cpp
KM_WARNING("This is a warning message {} ",1);

```
> [!CAUTION]
> Dont make other logger
