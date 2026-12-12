// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#pragma once
#include <array>
#include <chrono>
#include <limits>
#include <string>

#include <scopetrace/measurement_point.h>

namespace sct
{
inline int get_next_scope_point_id()
{
    static int id{0};
    return id++;
}

constexpr int SAMPLE_MAX_COUNT{1000};

struct ScopePointsNames
{
    ScopePointsNames(int id, const std::string& name)
    {
        _name[id] = name;
    };
    static std::array<std::string, SAMPLE_MAX_COUNT> _name;
};

class PerformanceSummary
{
public:
    PerformanceSummary() noexcept = default;
    ~PerformanceSummary() noexcept = default;

    void subscribe(int id) noexcept
    {
        _count = id + 1;
    }

    double get_measure(int id) const noexcept
    {
        return _points[id].average();
    }

    void update(int id, double average, double sample) noexcept
    {
        _points[id].update(sample, average);
    }

    std::string to_string() const;

private:
    int _count = 0;
    std::array<MeasurementPoint, SAMPLE_MAX_COUNT> _points;
};

extern PerformanceSummary performance_summary;

class ScopePoint
{
public:
    explicit ScopePoint(int id) noexcept;
    ~ScopePoint() noexcept;
    ScopePoint(const ScopePoint&) = delete;
    ScopePoint& operator=(const ScopePoint&) = delete;

private:
    int _id;
    std::chrono::time_point<std::chrono::steady_clock> _start;
};
} // namespace sct

#define STR_EXPAND(tok) #tok
#define STR(tok) STR_EXPAND(tok)

#define SCOPE_PERFORMANCE(D)                                                                       \
    static int id(sct::get_next_scope_point_id());                                                 \
    sct::ScopePoint D(id);                                                                         \
    static sct::ScopePointsNames scope_point_names(id, STR(D));