# scopetrace

`scopetrace` is a lightweight C++ static library for measuring execution time by named scope. It records average, minimum, and maximum timing samples through `SCOPE_PERFORMANCE`.

## Header

Include the public API with:

```cpp
#include <scopetrace/scopetrace.h>
```

## Usage

Place `SCOPE_PERFORMANCE(name)` at the start of a scope. The macro registers and measures that scope, then updates `sct::performance_summary` when the scope ends.

```cpp
#include <chrono>
#include <iostream>
#include <thread>

#include <scopetrace/scopetrace.h>

int main()
{
    for (int iteration = 0; iteration < 100; ++iteration)
    {
        SCOPE_PERFORMANCE(RecordLatency);
        std::this_thread::sleep_for(std::chrono::milliseconds{1});
    }

    std::cout << sct::performance_summary.to_string();
}
```

The macro expands to a named `sct::ScopePoint` and registers the scope name in `sct::ScopePointsNames`. By default, timing values are measured in milliseconds or microseconds according to the `ScopePoint` implementation used by the application.

## Supported operations

- `SCOPE_PERFORMANCE(scope_name)` starts measurement for the named scope.
- `sct::performance_summary.to_string()` returns the collected average, minimum, and maximum statistics.
- `sct::PerformanceSummary::get_measure(id)` retrieves the average for a scope ID.
- `sct::PerformanceSummary::update(id, average, sample)` updates stored measurement data.

## CMake integration

```cmake
find_package(scopetrace REQUIRED)
target_link_libraries(my_app PRIVATE scopetracelib::scopetracelib)
```
