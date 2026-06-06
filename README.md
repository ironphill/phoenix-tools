# Phoenix Tools Library

Phoenix Tools is a repository of reusable software development tools, utilities, and infrastructure components for C++ projects.

## Local Development Environment (Windows)
### Dependencies

#### Visual Studio 2018

* Visual Studio 2019 with the **Desktop development with C++** workload installed
* CMake installed and available in `PATH`
* Git installed and available in `PATH`


#### Google Test Library

- [GoogleTest 1.8.1 Setup (Windows)](doc/GOOGLETEST_1_8_1_LOCAL_MACHINE_SETUP_WIN.md)


## Configure and Build

Make folder build if not present 

```
mkdir build
```

Then,
```
cmake -S . -B build -G "Visual Studio 16 2019" -A x64 -DCMAKE_PREFIX_PATH="C:/Program Files/googletest"
cmake --build build --config Release
```