# scopetrace

`scopetrace` is a lightweight C++ static library for measuring execution time by named scope. It records average, minimum, and maximum timing samples through `SCOPE_PERFORMANCE`.

## Header

Include the public API with:

```cpp
#include <scopetrace/scopetrace.h>
```

## C++ version support

`scopetrace` requires **C++17** or later. Its public and implementation code use C++17-compatible standard library types and language features, including:

- `std::chrono::steady_clock`
- `std::array`
- `std::string`
- `std::chrono::duration` and duration literals
- Deleted and defaulted special member functions

Configure C++17 in the consuming CMake target:

```cmake
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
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

The macro expands to a named `sct::ScopePoint` and registers the scope name in `sct::ScopePointsNames`. Timing values are captured with `std::chrono::steady_clock`, which is suitable for elapsed-time measurements because it is monotonic and is not affected by wall-clock changes.

## Example walkthrough

The example measures a repeated `sleep_for` operation 100 times:

1. `SCOPE_PERFORMANCE(RecordLatency)` expands into a static scope ID, a scope-name registration, and an `sct::ScopePoint` object.
2. Creating the `ScopePoint` records the start time with `std::chrono::steady_clock::now()`.
3. `std::this_thread::sleep_for(std::chrono::milliseconds{1})` keeps the measured scope active for approximately one millisecond.
4. At the end of each loop iteration, the `ScopePoint` destructor records the elapsed time and passes it to `sct::performance_summary`.
5. `sct::performance_summary.to_string()` formats the samples for the named scope as average, minimum, and maximum values.

The library therefore samples scope lifetime rather than manually invoking separate start and stop methods. Each loop iteration creates and destroys the same named scope, allowing the summary to accumulate repeated measurements.

The following lifecycle applies to every scope measurement:

```text
scope entry -> steady-clock start -> work executes -> scope exit -> elapsed-time update
```

The exact displayed units depend on the conversion performed by the application or test code. In the example, the measured work is in milliseconds because the scope contains a one-millisecond sleep.

For more detailed measurements, keep the macro inside the narrowest scope that contains the work to measure. The macro should not be placed around unrelated setup or repeated control flow that is not intended to contribute to the measured duration.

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
