// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#include <iostream>

#include <gtest/gtest.h>

#include <riff_core/variant_db.h>
#include <riff_core/riff_pipeline.h>

namespace
{
class Gain
{
public:
    explicit Gain(int g) noexcept
        : _g(g)
    {
    }
    inline void apply(int& n) const noexcept
    {
        n *= _g;
    }

private:
    int _g;
};
class Add
{
public:
    explicit Add(int a) noexcept
        : _a(a)
    {
    }
    inline void apply(int& n) const noexcept
    {
        n += _a;
    }

private:
    int _a;
};

class CaptureAddress
{
public:
    explicit CaptureAddress(const int*& out_addr) noexcept
        : _out_addr(out_addr)
    {
    }

    void apply(int& n) const noexcept
    {
        _out_addr = &n;
    }

private:
    const int*& _out_addr;
};

} // namespace

TEST(RiffIntegerPipelineTest, EmptyPipelineLeavesReferencedValueUnchanged)
{
    using namespace riff;

    auto pipeline = create_pipeline<int>();
    int value{5};

    run_pipeline(pipeline, value);

    EXPECT_EQ(value, 5);
}

TEST(RiffIntegerPipelineTest, AppliesAllFiltersInOrderToReferencedValue)
{
    using namespace riff;

    auto pipeline = create_pipeline<int>(Gain{10}, Gain{2}, Gain{3});
    int value{5};

    run_pipeline(pipeline, value);

    EXPECT_EQ(value, 5 * 10 * 2 * 3);
}

TEST(RiffIntegerPipelineTest, FiltersAreAppliedInDeclaredOrder)
{
    using namespace riff;

    auto pipeline = create_pipeline<int>(Add{2}, Gain{3});
    int value{5};

    run_pipeline(pipeline, value);

    EXPECT_EQ(value, (5 + 2) * 3);
}

TEST(RiffIntegerPipelineTest, PipelineOperatesOnOriginalObjectByReference)
{
    using namespace riff;

    const int* seen_addr{nullptr};
    auto pipeline = create_pipeline<int>(CaptureAddress{seen_addr}, Gain{2});
    int value{7};

    run_pipeline(pipeline, value);

    EXPECT_EQ(seen_addr, &value);
    EXPECT_EQ(value, 14);
}
