// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#pragma once
#include <limits>
#include <string>

namespace sct
{
class MeasurementPoint
{
public:
    MeasurementPoint() noexcept = default;
    ~MeasurementPoint() noexcept = default;

    void update(double sample, double average) noexcept
    {
        _sample = sample;
        _average = average;

        _max = (_sample > _max) ? _sample : _max;
        _min = (_sample < _min) ? _sample : _min;
    }

    double average() const noexcept
    {
        return _average;
    }

    std::string to_string() const
    {
        using std::to_string;
        const auto average = to_string(_average);
        const auto min = to_string(_min);
        const auto max = to_string(_max);

        return "avg: " + average + " min:" + min + " max:" + max;
    }

private:
    double _sample = 0.0;
    double _average = 0.0;
    double _min = std::numeric_limits<double>::max();
    double _max = std::numeric_limits<double>::lowest();
};
} // namespace sct