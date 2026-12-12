# riffcore VariantDB

`riff::VariantDB<KeyT, ValueT>` stores variant values behind keys. It is useful when one key can hold several alternative types.

## Header

```cpp
#include <riffcore/variant_db.h>
```

## C++ version support

`VariantDB` requires **C++17** or later. It uses standard library features introduced in C++17, including:

- `std::variant`
- `std::visit()`
- `std::get_if()`
- Structured bindings
- `if` initializers

Configure a C++17-compatible compiler or enable C++17 in the consuming target:

```cmake
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
```

## Advantages and use cases

`VariantDB` combines fast key lookup with a restricted set of value types. It is useful when a collection must store heterogeneous values while preventing values outside the declared `std::variant` alternatives.

Advantages include:

- **Heterogeneous typed storage:** A key can represent different kinds of data, such as an image, file path, numeric setting, or boolean flag.
- **Safe typed access:** `get_if<T>()` checks both key presence and active variant type before returning a pointer.
- **Runtime dispatch:** `visit()` handles each alternative in a single call instead of manually testing every type.
- **Controlled replacement:** `insert_or_assign<T>()` can replace both the value and its concrete variant type.
- **Simple insertion rules:** `try_emplace<T>()` inserts only when the key is absent and reports whether insertion occurred.

Common use cases include:

- Image metadata, where keys may hold dimensions, formats, brightness values, or file paths.
- Application configuration, where settings have different scalar or structured types.
- Pipeline intermediates, where named stages may produce results of several supported types.
- Plugin or format registries that associate names with a fixed set of supported implementations or values.

For a collection where every value has the same type, `std::unordered_map<KeyT, ValueT>` is generally simpler and should be preferred. `VariantDB` is most valuable when heterogeneous values are explicitly intended and compile-time variant alternatives provide the needed type coverage.

## Function reference

| Function | Return type | Description |
|---|---|---|
| `contains(const KeyT& key)` | `bool` | Returns `true` when the key exists. |
| `reserve(std::size_t count)` | `void` | Reserves capacity for at least `count` keys. |
| `size()` | `std::size_t` | Returns the number of stored key/value pairs. |
| `erase(const KeyT& key)` | `bool` | Removes the key and returns `true` when it existed. |
| `clear()` | `void` | Removes all keys and values. |
| `try_emplace<T>(KeyT key, Args&&... args)` | `bool` | Inserts a `T` value only when the key is absent. |
| `insert_or_assign<T>(KeyT key, Args&&... args)` | `void` | Inserts `T` or replaces the existing value. |
| `get_if<T>(const KeyT& key)` | `T*` | Returns a typed pointer, or `nullptr` if missing or holding another type. |
| `get_if<T>(const KeyT& key) const` | `const T*` | Const typed access; returns `nullptr` if unavailable. |
| `find(const KeyT& key)` | `ValueT*` | Returns the stored variant pointer, or `nullptr` if missing. |
| `find(const KeyT& key) const` | `const ValueT*` | Const access to the stored variant pointer. |
| `visit(const KeyT& key, Visitor&& visitor)` | `bool` | Calls `visitor` with the stored value and returns `false` if the key is missing. |

## Create a database

```cpp
#include <cstdint>
#include <string>
#include <variant>

#include <riffcore/variant_db.h>

struct Image
{
    int width;
    int height;
    std::uint8_t brightness;
};

using ImageValue = std::variant<Image, std::string, int, double>;

riff::VariantDB<std::string, ImageValue> database;
```

## Insert values

### `try_emplace()`

`try_emplace()` inserts a typed value only when the key is absent. It returns `true` when inserted and `false` when the key already exists.

```cpp
if (database.try_emplace<Image>("preview", Image{1920, 1080, 128}))
{
    // The preview key did not exist and the image was inserted.
}

// This call leaves "preview" unchanged.
database.try_emplace<std::string>("preview", "fallback-preview");
```

### `insert_or_assign()`

`insert_or_assign()` inserts a value when the key is absent and replaces it when the key exists. It returns `void`.

```cpp
database.insert_or_assign<Image>("preview", Image{1920, 1080, 128});
database.insert_or_assign<std::string>("preview", "fallback-preview");
```

After this example, `preview` exists and contains `std::string` instead of `Image`.

## Read values

Use `get_if<T>()` to read a value only when it has the requested type.

```cpp
if (const std::string* preview_name = database.get_if<std::string>("preview"); preview_name)
{
    // Use *preview_name.
}

if (const Image* preview = database.get_if<Image>("preview"); preview)
{
    // Use preview->width, preview->height, or preview->brightness.
}
```

Use `find()` when the value type is not known in advance:

```cpp
if (ImageValue* value = database.find("preview"); value)
{
    // value is a pointer to the stored std::variant.
}
```

Use `visit()` to handle every possible alternative:

```cpp
database.visit("preview", [](const auto& value)
{
    // Handle Image, std::string, int, or double.
});
```

## Other operations

- `contains(key)` checks whether a key exists.
- `reserve(count)` reserves hash-table capacity.
- `size()` returns the number of stored keys.
- `erase(key)` removes a key and returns `true` when it existed.
- `clear()` removes every key and value.

## CMake integration

```cmake
find_package(riffcore REQUIRED)
target_link_libraries(my_app PRIVATE riffcore::riffcore)
```
