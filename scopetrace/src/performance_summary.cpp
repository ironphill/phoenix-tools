// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#include <scopetrace/scopetrace.h>

namespace sct
{
PerformanceSummary performance_summary;
}

std::string sct::PerformanceSummary::to_string() const
{
    std::string str;
    using std::to_string;
    for (int i{0}; i < _count; i++)
    {
        const auto& name = ScopePointsNames::_name[i];
        str += name + " " + _points[i].to_string() + "\n";
    }
    return str;
}
