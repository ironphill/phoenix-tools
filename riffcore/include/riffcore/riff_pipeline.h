// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#pragma once

#include <vector>
#include <memory>

namespace riff
{

/**
 * @brief Interface for a filter that transforms a data object.
 * @tparam D Data type processed by the filter.
 */
template <typename D>
class Filter
{
public:
    /**
     * @brief Applies the filter transformation to a data object.
     * @param n Data object to modify.
     */
    virtual void apply(D& n) = 0;

    /** @brief Destroys the filter. */
    virtual ~Filter() = default;
};

/**
 * @brief Adapts a concrete filter object to the Filter<D> interface.
 * @tparam D Data type processed by the adapter.
 * @tparam T Concrete filter type stored by the adapter.
 */
template <typename D, typename T>
class FilterAdapter : public Filter<D>
{
public:
    /**
     * @brief Constructs the adapter and stores a concrete filter.
     * @tparam U Type of the filter object passed to the constructor.
     * @param filter Filter object providing an apply(D&) method.
     */
    template <typename U>
    FilterAdapter(U&& filter)
        : _filter(std::forward<U>(filter))
    {
    }
    /**
     * @brief Applies the stored concrete filter to a data object.
     * @param n Data object passed to the concrete filter.
     */
    virtual void apply(D& n)
    {
        _filter.apply(n);
    }

private:
    /** @brief Concrete filter implementation adapted by this class. */
    T _filter;
};

/**
 * @brief Creates a type-erased filter owned by a unique pointer.
 * @tparam D Data type processed by the filter.
 * @tparam F Concrete filter type.
 * @param f Filter object providing an apply(D&) method.
 * @return Unique pointer to a Filter<D> adapter containing f.
 */
template <typename D, typename F>
std::unique_ptr<Filter<D>> create_filter(F f)
{
    using filter_t = std::decay_t<F>;
    return std::make_unique<FilterAdapter<D, filter_t>>(std::forward<F>(f));
}

/**
 * @brief Creates an ordered pipeline from one or more filter objects.
 * @tparam D Data type processed by every filter in the pipeline.
 * @tparam Fs Types of the supplied filter objects.
 * @param args Filter objects stored in declaration order.
 * @return Vector of owned Filter<D> instances.
 */
template <typename D, typename... Fs>
std::vector<std::unique_ptr<Filter<D>>> create_pipeline(Fs&&... args)
{
    std::vector<std::unique_ptr<Filter<D>>> pipeline;
    pipeline.reserve(sizeof...(Fs));
    (pipeline.emplace_back(create_filter<D>(std::forward<Fs>(args))), ...);
    return pipeline;
}

/**
 * @brief Executes every filter in a pipeline in declaration order.
 * @tparam D Data type processed by the pipeline.
 * @param pipeline Ordered collection of filters to execute.
 * @param n Data object passed by reference to each filter.
 */
template <typename D>
void run_pipeline(const std::vector<std::unique_ptr<Filter<D>>>& pipeline, D& n)
{
    for (const auto& f : pipeline)
    {
        f->apply(n);
    }
}
} // namespace riff
