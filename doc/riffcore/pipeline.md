# riffcore Pipeline

The riffcore pipeline framework runs an ordered sequence of filters against a data object. Every filter receives the original object by reference and can modify it in place.

## Header

```cpp
#include <riffcore/riff_pipeline.h>
```

## Define filters

A filter is a class or function object that provides `apply(D&)`, where `D` is the data type processed by the pipeline.

```cpp
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

struct Image
{
    Image(int width, int height)
        : _width(width)
        , _height(height)
        , _pixels(static_cast<std::size_t>(width) * static_cast<std::size_t>(height))
    {
    }

    int _width;
    int _height;
    std::vector<std::uint8_t> _pixels;
};

class ClampPixels
{
public:
    explicit ClampPixels(std::uint8_t minimum)
        : _minimum(minimum)
    {
    }

    void apply(Image& image)
    {
        for (std::uint8_t& pixel : image._pixels)
        {
            pixel = std::max(pixel, _minimum);
        }
    }

private:
    std::uint8_t _minimum;
};

class AdjustBrightness
{
public:
    explicit AdjustBrightness(int amount)
        : _amount(amount)
    {
    }

    void apply(Image& image)
    {
        for (std::uint8_t& pixel : image._pixels)
        {
            pixel = static_cast<std::uint8_t>(
                std::clamp(static_cast<int>(pixel) + _amount, 0, 255));
        }
    }

private:
    int _amount;
};

class ApplyGamma
{
public:
    explicit ApplyGamma(double gamma)
        : _gamma(gamma)
    {
    }

    void apply(Image& image)
    {
        for (std::uint8_t& pixel : image._pixels)
        {
            const double normalized = pixel / 255.0;
            const double corrected = std::pow(normalized, 1.0 / _gamma);
            pixel = static_cast<std::uint8_t>(
                std::clamp(corrected * 255.0, 0.0, 255.0));
        }
    }

private:
    double _gamma;
};
```

## Create and run a pipeline

`create_pipeline<D>()` accepts filters and stores them in declaration order. `run_pipeline()` applies each filter to the supplied object.

```cpp
#include <riffcore/riff_pipeline.h>

int main()
{
    Image image{2, 2};
    image._pixels = {100, 120, 180, 220};

    auto pipeline = riff::create_pipeline<Image>(
        ClampPixels(64),
        AdjustBrightness(20),
        ApplyGamma(2.2));

    riff::run_pipeline(pipeline, image);
}
```

The filters execute in this order:

1. `ClampPixels(64)` prevents every pixel from falling below 64.
2. `AdjustBrightness(20)` adds 20 to each pixel and clamps the result to the valid byte range from 0 through 255.
3. `ApplyGamma(2.2)` converts each pixel to normalized floating-point intensity, applies gamma correction, and converts it back to an 8-bit value.

### Example walkthrough

The example creates a $2 \times 2$ `Image` with a width of 2 pixels, a height of 2 pixels, and a four-byte pixel buffer:

```text
[100, 120, 180, 220]
```

`create_pipeline<Image>()` stores the three filters in declaration order. `run_pipeline()` passes the original `image` object to every filter, so each stage modifies the same `_pixels` buffer.

The pipeline performs these operations:

- `ClampPixels` leaves all four initial values unchanged because each value is already at least 64.
- `AdjustBrightness` produces `[120, 140, 200, 240]` by adding 20 to every sample.
- `ApplyGamma` transforms the brightness-adjusted samples into corrected 8-bit values using $value = (value / 255)^{1 / 2.2} \times 255$.

The pipeline can replace one filter or add another filter without changing `Image` or the pipeline runner. Filters are independent and receive `Image&`, while `run_pipeline()` controls the order and ownership of the complete sequence.

## CMake integration

```cmake
find_package(riffcore REQUIRED)
target_link_libraries(my_app PRIVATE riffcore::riffcore)
```
