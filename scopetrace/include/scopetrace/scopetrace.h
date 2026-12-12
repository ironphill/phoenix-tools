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
/**
 * @brief Returns a new unique scope-point identifier.
 * @return Monotonically increasing scope-point identifier.
 */
inline int get_next_scope_point_id()
{
    static int id{0};
    return id++;
}

/** @brief Maximum number of scope points and names supported by the library. */
constexpr int SAMPLE_MAX_COUNT{1000};

/**
 * @brief Associates scope-point identifiers with display names.
 *
 * Constructing this object stores name for id in the global name registry.
 */
struct ScopePointsNames
{
    /**
     * @brief Registers a display name for a scope-point identifier.
     * @param id Scope-point identifier.
     * @param name Display name associated with id.
     */
    ScopePointsNames(int id, const std::string& name)
    {
        _name[id] = name;
    }

    /** @brief Copy-constructs a ScopePointsNames object. */
    ScopePointsNames(const ScopePointsNames&) noexcept = default;
    /** @brief Copy-assigns a ScopePointsNames object. @return Reference to this object. */
    ScopePointsNames& operator=(const ScopePointsNames&) noexcept = default;

    /** @brief Move-constructs a ScopePointsNames object. */
    ScopePointsNames(ScopePointsNames&&) noexcept = default;
    /** @brief Move-assigns a ScopePointsNames object. @return Reference to this object. */
    ScopePointsNames& operator=(ScopePointsNames&&) noexcept = default;

    /** @brief Destroys the ScopePointsNames object. */
    ~ScopePointsNames() noexcept = default;

    /** @brief Registry mapping scope-point identifiers to display names. */
    static std::array<std::string, SAMPLE_MAX_COUNT> _name;
};

/**
 * @brief Stores timing measurements for registered scope points.
 */
class PerformanceSummary
{
public:
    /** @brief Constructs an empty performance-summary object. */
    PerformanceSummary() noexcept = default;

    /** @brief Copy-constructs a performance summary. */
    PerformanceSummary(const PerformanceSummary&) noexcept = default;
    /** @brief Copy-assigns a performance summary. @return Reference to this object. */
    PerformanceSummary& operator=(const PerformanceSummary&) noexcept = default;

    /** @brief Move-constructs a performance summary. */
    PerformanceSummary(PerformanceSummary&&) noexcept = default;
    /** @brief Move-assigns a performance summary. @return Reference to this object. */
    PerformanceSummary& operator=(PerformanceSummary&&) noexcept = default;

    /** @brief Destroys the performance-summary object. */
    ~PerformanceSummary() noexcept = default;

    /**
     * @brief Registers a scope-point identifier for summary output.
     * @param id Scope-point identifier to include.
     */
    void subscribe(int id) noexcept
    {
        _count = id + 1;
    }

    /**
     * @brief Gets the current average measurement for a scope point.
     * @param id Scope-point identifier.
     * @return Average measurement stored for id.
     */
    double get_measure(int id) const noexcept
    {
        return _points[id].average();
    }

    /**
     * @brief Updates average and sample statistics for a scope point.
     * @param id Scope-point identifier.
     * @param average New average measurement.
     * @param sample Latest raw measurement sample.
     */
    void update(int id, double average, double sample) noexcept
    {
        _points[id].update(sample, average);
    }

    /**
     * @brief Formats registered scope names and timing statistics.
     * @return Multi-line string containing average, minimum, and maximum values.
     */
    std::string to_string() const;

private:
    /** @brief Number of subscribed scope points. */
    int _count = 0;

    /** @brief Measurement statistics indexed by scope-point identifier. */
    std::array<MeasurementPoint, SAMPLE_MAX_COUNT> _points;
};

/** @brief Global performance-summary instance updated by ScopePoint objects. */
extern PerformanceSummary performance_summary;

/**
 * @brief RAII timer that records elapsed time when its scope ends.
 *
 * Copying and moving are disabled because each object owns a unique timer
 * lifetime and scope-point identifier.
 */
class ScopePoint
{
public:
    /**
     * @brief Starts timing a scope-point identifier.
     * @param id Scope-point identifier receiving the elapsed-time sample.
     */
    explicit ScopePoint(int id) noexcept;

    /** @brief ScopePoint objects cannot be copy-constructed. */
    ScopePoint(const ScopePoint&) = delete;
    /** @brief ScopePoint objects cannot be copy-assigned. @return Reference to this object. */
    ScopePoint& operator=(const ScopePoint&) = delete;

    /** @brief ScopePoint objects cannot be move-constructed. */
    ScopePoint(ScopePoint&&) = delete;
    /** @brief ScopePoint objects cannot be move-assigned. @return Reference to this object. */
    ScopePoint& operator=(ScopePoint&&) = delete;

    /** @brief Stops timing and updates the global performance summary. */
    ~ScopePoint() noexcept;

private:
    /** @brief Scope-point identifier receiving the elapsed-time sample. */
    int _id;

    /** @brief Monotonic start time captured by the constructor. */
    std::chrono::time_point<std::chrono::steady_clock> _start;
};
} // namespace sct

#define STR_EXPAND(tok) #tok
#define STR(tok) STR_EXPAND(tok)

/**
 * @brief Registers and measures a named scope for the lifetime of D.
 * @param D Variable name for the resulting ScopePoint object.
 */
#define SCOPE_PERFORMANCE(D)                                                                       \
    static int id(sct::get_next_scope_point_id());                                                 \
    sct::ScopePoint D(id);                                                                         \
    static sct::ScopePointsNames scope_point_names(id, STR(D));