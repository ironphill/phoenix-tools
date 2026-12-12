# Phoenix Tools

Phoenix Tools is a repository of reusable software development tools, utilities, and infrastructure components for C++ projects.

## Libraries

### `riffcore`

- [Documentation](doc/riffcore/README.md)
- [VariantDB documentation](doc/riffcore/variant-db.md)
- [Pipeline documentation](doc/riffcore/pipeline.md)
- A small reusable C++ core library.
- Provides generic utility components:
  - `riff::VariantDB<KeyT, ValueT>`: a variant-backed associative container supporting typed storage, safe access, and runtime visitation.
  - `riff::create_pipeline` / `riff::run_pipeline`: a simple pipeline/filter framework for applying a sequence of operations to data objects.
- Designed for easy integration into C++ projects that need lightweight data-flow and variant storage building blocks.

### `scopetrace`

- [Documentation](doc/scopetrace/README.md)
- A lightweight C++ static library for scope-based tracing and instrumentation.
- Lets you mark execution scopes and measurement points with minimal overhead.
- Focused on simplicity, low runtime cost, and easy integration into existing C++ code.

## Local Development Environment (Windows)
### Dependencies

#### Visual Studio 2019

* Visual Studio 2019 with the **Desktop development with C++** workload installed
* CMake installed and available in `PATH`
* Git installed and available in `PATH`


#### Google Test Library

- [GoogleTest 1.8.1 Setup (Windows)](doc/googletests/GOOGLETEST_1_8_1_LOCAL_MACHINE_SETUP_WIN.md)


### Configure and Build

Create the `build` directory if it does not already exist:

```
mkdir build
```

Then,
```
cmake -S . -B build -G "Visual Studio 16 2019" -A x64 -DCMAKE_PREFIX_PATH="C:/Program Files/googletest"
cmake --build build --config Release
```