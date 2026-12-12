# riffcore

`riffcore` provides lightweight C++ utilities for variant-backed key/value storage and ordered data pipelines.

## Headers

- `<riffcore/variant_db.h>` defines `riff::VariantDB<KeyT, ValueT>`.
- `<riffcore/riff_pipeline.h>` defines `riff::create_pipeline()` and `riff::run_pipeline()`.

## VariantDB

`VariantDB` stores values in a `std::variant` keyed by a `KeyT`. Use typed insertion and typed access to work with the stored values.

```cpp
#include <string>
#include <variant>

#include <riffcore/variant_db.h>

int main()
{
    using Value = std::variant<std::string, int>;

    riff::VariantDB<std::string, Value> database;

    database.try_emplace<int>("answer", 42);

    if (const int* answer = database.get_if<int>("answer"); answer)
    {
        // answer points to 42.
    }

    database.insert_or_assign<std::string>("answer", "overwritten");

    database.visit("answer", [](const auto& value)
    {
        // Handles every alternative in the variant.
    });
}
```

Useful methods include `contains()`, `reserve()`, `size()`, `erase()`, `clear()`, `find()`, `get_if()`, and `visit()`.

## Pipeline

Create a pipeline by passing filter objects that implement `apply(D&)`. Filters are stored and executed in declaration order.

```cpp
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

#include <riffcore/riff_pipeline.h>

struct Image
{
    std::vector<std::uint8_t> pixels;
};

class ClampPixels
{
public:
    explicit ClampPixels(std::uint8_t minimum)
        : minimum(minimum)
    {
    }

    void apply(Image& image)
    {
        for (std::uint8_t& pixel : image.pixels)
        {
            pixel = std::max(pixel, minimum);
        }
    }

private:
    std::uint8_t minimum;
};

class AdjustBrightness
{
public:
    explicit AdjustBrightness(int amount)
        : amount(amount)
    {
    }

    void apply(Image& image)
    {
        for (std::uint8_t& pixel : image.pixels)
        {
            pixel = static_cast<std::uint8_t>(
                std::clamp(static_cast<int>(pixel) + amount, 0, 255));
        }
    }

private:
    int amount;
};

class ApplyGamma
{
public:
    explicit ApplyGamma(double gamma)
        : gamma(gamma)
    {
    }

    void apply(Image& image)
    {
        for (std::uint8_t& pixel : image.pixels)
        {
            const double normalized = pixel / 255.0;
            const double corrected = std::pow(normalized, 1.0 / gamma);
            pixel = static_cast<std::uint8_t>(std::clamp(corrected * 255.0, 0.0, 255.0));
        }
    }

private:
    double gamma;
};

int main()
{
    Image image{{100, 120, 180, 220}};

    auto pipeline = riff::create_pipeline<Image>(
        ClampPixels(64),
        AdjustBrightness(20),
        ApplyGamma(2.2));

    riff::run_pipeline(pipeline, image);

    // image.pixels contains the processed RGB/luminance samples.
}
```

Every filter receives the original data object by reference, so pipeline stages can transform it in place.

## CMake integration

```cmake
find_package(riffcore REQUIRED)
target_link_libraries(my_app PRIVATE riffcore::riffcore)
```
