# riffcore VariantDB

`riff::VariantDB<KeyT, ValueT>` stores variant values behind keys. It is useful when one key can hold several alternative types.

## Header

```cpp
#include <riffcore/variant_db.h>
```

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
