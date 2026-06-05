
# ScopeTrace

ScopeTrace is a lightweight C++ static library for scope-based tracing and instrumentation.
It allows you to mark execution points in your code with minimal overhead and without requiring complex setup.
The design is focused on simplicity, low runtime cost, and ease of integration into existing C++ projects.

### Build (Windows)
- Generate the project
```
cmake -DCMAKE_PREFIX_PATH="C:\Program Files\googletest" ../ -G "Visual Studio 16 2019"
```
- Build 
```
cmake --build . --config Release
```
- Install
```
cmake --install . --config Release --prefix "C:\Program Files\scopetrace"
```

## Run ScopeTrace GTests in Docker from Windows host

The Dockerfile for ScopeTrace tests is located at:
```
dev_env\docker\Dockerfile.scopetrace.gtests
```

Open a terminal in the repository root and build the image:
```
cd dev_env
docker build -f docker/Dockerfile.scopetrace.gtests -t scopetrace-gtests .
```

rebuild
```
cd dev_env
docker build --no-cache -f docker/Dockerfile.scopetrace.gtests -t scopetrace-gtests .
```


Run the tests:
```
docker run --rm scopetrace-gtests
```

This Docker image builds the `dev_env\scopetrace` project and runs the tests from `dev_env\scopetrace\tests`.

## GitHub Actions

The repository includes a GitHub Actions workflow that builds this Docker image and runs the ScopeTrace GTests automatically on push and pull request.
