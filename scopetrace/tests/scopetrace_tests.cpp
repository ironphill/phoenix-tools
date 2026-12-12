// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#include <gtest/gtest.h>
#include <chrono>
#include <iostream>
#include <thread>

#include <scopetrace/scopetrace.h>

template <class Rep, class Period>
void precise_sleep(std::chrono::duration<Rep, Period> duration);

TEST(ScopeTraceTests, OneMillisecondsTest)
{
    constexpr int ITERS_COUNT{300};

    for (int i = 0; i < ITERS_COUNT; ++i)
    {
        SCOPE_PERFORMANCE(basic_example_milliseconds);
        precise_sleep(std::chrono::milliseconds{1});
    }

    std::cout << sct::performance_summary.to_string();
}

TEST(ScopeTraceTests, HundredMicrosecondsTest)
{
    constexpr int ITERS_COUNT{300};

    for (int i = 0; i < ITERS_COUNT; ++i)
    {
        SCOPE_PERFORMANCE(basic_example_microseconds);
        precise_sleep(std::chrono::microseconds{100});
    }

    std::cout << sct::performance_summary.to_string();
}

TEST(ScopeTraceTests, PerformanceSummaryUpdateStoresLatestAverage)
{
    sct::PerformanceSummary summary;

    summary.subscribe(0);
    summary.update(0, 12.5, 18.0);

    EXPECT_DOUBLE_EQ(summary.get_measure(0), 12.5);
}

TEST(ScopeTraceTests, PerformanceSummaryToStringContainsRegisteredNameAndStats)
{
    sct::PerformanceSummary summary;

    sct::ScopePointsNames::_name[0] = "manual_scope";
    summary.subscribe(0);
    summary.update(0, 7.0, 9.0);
    summary.update(0, 8.0, 5.0);

    const std::string text = summary.to_string();

    EXPECT_NE(text.find("manual_scope"), std::string::npos);
    EXPECT_NE(text.find("avg: 8.000000"), std::string::npos);
    EXPECT_NE(text.find("min:5.000000"), std::string::npos);
    EXPECT_NE(text.find("max:9.000000"), std::string::npos);
}

TEST(ScopeTraceTests, ScopePointMeasuresPositiveElapsedTime)
{
    const int id = sct::get_next_scope_point_id();
    sct::ScopePointsNames::_name[id] = "direct_scope_point";

    {
        sct::ScopePoint point(id);
        precise_sleep(std::chrono::microseconds{200});
    }

    EXPECT_GT(sct::performance_summary.get_measure(id), 0.0);
}

TEST(ScopeTraceTests, ScopePerformanceMacroRegistersScopeName)
{
    {
        SCOPE_PERFORMANCE(scope_name_from_macro);
        precise_sleep(std::chrono::microseconds{150});
    }

    const std::string summary = sct::performance_summary.to_string();

    EXPECT_NE(summary.find("scope_name_from_macro"), std::string::npos);
}

TEST(ScopeTraceTests, NestedScopesSumIsCloseToOuterScopeMeasurement)
{
    constexpr double kMaxDifferencePercent{15.0};

    const int outer_id = sct::get_next_scope_point_id();
    const int inner_id_1 = sct::get_next_scope_point_id();
    const int inner_id_2 = sct::get_next_scope_point_id();

    sct::ScopePointsNames::_name[outer_id] = "outer_scope";
    sct::ScopePointsNames::_name[inner_id_1] = "inner_scope_1";
    sct::ScopePointsNames::_name[inner_id_2] = "inner_scope_2";

    for (int i = 0; i < 300; i++)
    {
        {
            sct::ScopePoint outer_scope(outer_id);

            {
                sct::ScopePoint inner_scope_1(inner_id_1);
                precise_sleep(std::chrono::milliseconds{2});
            }

            {
                sct::ScopePoint inner_scope_2(inner_id_2);
                precise_sleep(std::chrono::milliseconds{3});
            }
        }
    }

    const double outer_measure = sct::performance_summary.get_measure(outer_id);
    const double inner_sum = sct::performance_summary.get_measure(inner_id_1) +
                             sct::performance_summary.get_measure(inner_id_2);

    std::cout << "inner sum: " << inner_sum << std::endl;
    std::cout << "outer sum: " << outer_measure << std::endl;

    ASSERT_GT(outer_measure, 0.0);
    ASSERT_GT(inner_sum, 0.0);
    EXPECT_NEAR(inner_sum, outer_measure, outer_measure * kMaxDifferencePercent / 100.0);
}

// Entry point for gtest
int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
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
