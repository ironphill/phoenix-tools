// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#pragma once
#include <limits>
#include <string>

namespace sct
{

/**
 * @brief Stores average and minimum/maximum timing statistics for one scope point.
 *
 * The class retains the latest sample and average, while maintaining the
 * minimum and maximum raw samples observed so far.
 */
class MeasurementPoint
{
public:
    /** @brief Constructs an empty measurement point with zero values. */
    MeasurementPoint() noexcept = default;

    /** @brief Copy-constructs the measurement statistics. */
    MeasurementPoint(const MeasurementPoint&) noexcept = default;
    /** @brief Copy-assigns the measurement statistics. @return Reference to this object. */
    MeasurementPoint& operator=(const MeasurementPoint&) noexcept = default;

    /** @brief Move-constructs the measurement statistics. */
    MeasurementPoint(MeasurementPoint&&) noexcept = default;
    /** @brief Move-assigns the measurement statistics. @return Reference to this object. */
    MeasurementPoint& operator=(MeasurementPoint&&) noexcept = default;

    /** @brief Destroys the measurement point. */
    ~MeasurementPoint() noexcept = default;

    /**
     * @brief Updates the latest sample and average measurement.
     *
     * The raw sample updates the stored minimum and maximum values.
     *
     * @param sample Latest elapsed-time sample.
     * @param average Updated average elapsed-time value.
     */
    void update(double sample, double average) noexcept
    {
        _sample = sample;
        _average = average;

        _max = (_sample > _max) ? _sample : _max;
        _min = (_sample < _min) ? _sample : _min;
    }

    /**
     * @brief Gets the current average measurement.
     * @return Current average elapsed-time value.
     */
    double average() const noexcept
    {
        return _average;
    }

    /**
     * @brief Formats the average, minimum, and maximum measurements.
     * @return String containing avg, min, and max values.
     */
    std::string to_string() const
    {
        using std::to_string;
        const auto average = to_string(_average);
        const auto min = to_string(_min);
        const auto max = to_string(_max);

        return "avg: " + average + " min:" + min + " max:" + max;
    }

private:
    /** @brief Latest raw elapsed-time sample. */
    double _sample = 0.0;
    /** @brief Current average elapsed-time value. */
    double _average = 0.0;
    /** @brief Minimum raw elapsed-time sample observed. */
    double _min = std::numeric_limits<double>::max();
    /** @brief Maximum raw elapsed-time sample observed. */
    double _max = std::numeric_limits<double>::lowest();
};
} // namespace sct