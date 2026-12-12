// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#include <chrono>
#include <iostream>
#include <thread>

#include <scopetrace/scopetrace.h>

template <class Rep, class Period>
void precise_sleep(std::chrono::duration<Rep, Period> duration);

int main()
{
    constexpr int ITERS_COUNT{300};

    for (int i = 0; i < ITERS_COUNT; ++i)
    {
        SCOPE_PERFORMANCE(basic_example_milliseconds);
        precise_sleep(std::chrono::milliseconds{1});
    }

    for (int i = 0; i < ITERS_COUNT; ++i)
    {
        SCOPE_PERFORMANCE(basic_example_microseconds);
        precise_sleep(std::chrono::microseconds{100});
    }

    std::cout << sct::performance_summary.to_string();
    return 0;
}

template <class Rep, class Period>
void precise_sleep(std::chrono::duration<Rep, Period> duration)
{
    using clock = std::chrono::steady_clock;
    const auto end = clock::now() + duration;

    while (clock::now() < end)
    {
    }
}
