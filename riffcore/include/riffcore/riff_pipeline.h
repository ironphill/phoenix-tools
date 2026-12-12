// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#pragma once

#include <vector>
#include <memory>

namespace riff
{
template <typename D>
class Filter
{
public:
    virtual void apply(D& n) = 0;
    virtual ~Filter() = default;
};

template <typename D, typename T>
class FilterAdapter : public Filter<D>
{
public:
    template <typename U>
    FilterAdapter(U&& filter)
        : _filter(std::forward<U>(filter))
    {
    }
    virtual void apply(D& n)
    {
        _filter.apply(n);
    }

private:
    T _filter;
};

template <typename D, typename F>
std::unique_ptr<Filter<D>> create_filter(F f)
{
    using filter_t = std::decay_t<F>;
    return std::make_unique<FilterAdapter<D, filter_t>>(std::forward<F>(f));
}

template <typename D, typename... Fs>
std::vector<std::unique_ptr<Filter<D>>> create_pipeline(Fs&&... args)
{
    std::vector<std::unique_ptr<Filter<D>>> pipeline;
    pipeline.reserve(sizeof...(Fs));
    (pipeline.emplace_back(create_filter<D>(std::forward<Fs>(args))), ...);
    return pipeline;
}

template <typename D>
void run_pipeline(const std::vector<std::unique_ptr<Filter<D>>>& pipeline, D& n)
{
    for (const auto& f : pipeline)
    {
        f->apply(n);
    }
}
} // namespace riff
