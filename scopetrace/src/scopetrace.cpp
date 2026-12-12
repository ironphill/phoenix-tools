// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#include <scopetrace/scopetrace.h>

sct::PerformanceSummary performance_summary;

sct::ScopePoint::ScopePoint(int id) noexcept
    : _id(id)
    , _start(std::chrono::steady_clock::now())
{
    performance_summary.subscribe(id);
}

sct::ScopePoint::~ScopePoint() noexcept
{
    constexpr double alpha = 1.0 / 15.0;

    const auto now = std::chrono::steady_clock::now();
    const auto elapsed = now - _start;

    using std::chrono::duration_cast;
    using std::chrono::microseconds;
    const auto elapsed_us = duration_cast<microseconds>(elapsed);

    const double sample = static_cast<double>(elapsed_us.count());
    const double previous = performance_summary.get_measure(_id);
    const double average = previous + alpha * (sample - previous);

    performance_summary.update(_id, average, sample);
}

std::array<std::string, sct::SAMPLE_MAX_COUNT> sct::ScopePointsNames::_name;
