# Phoenix Tools Library

Phoenix Tools is a repository of reusable software development tools, utilities, and infrastructure components for C++ projects.

## Development Environment
### Third-party Libraries
#### Google Test Library

- [GoogleTest 1.8.1 Setup (Windows)](docs/GOOGLETEST_1_8_1_SETUP.md)


## Configure and Build

```
mkdir build
cd build
cmake .. -G "Visual Studio 16 2019" -A x64 -DCMAKE_PREFIX_PATH="C:/Program Files/googletest"
cmake --build . --config Release
```

