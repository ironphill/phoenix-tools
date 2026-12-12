// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#include <iostream>
#include <string>
#include <vector>
#include <gtest/gtest.h>

// FT CMNTD TO BE DELETED #include <riff_core/format_conv.h>
#include <riff_core/variant_db.h>

#include <riff_core/riff_pipeline.h>

namespace
{
class SetFirstLetterA
{
public:
    explicit SetFirstLetterA() noexcept {}
    inline void apply(std::string& s) const noexcept
    {
        s[0] = 'A';
    }
};
class AppendSuffix
{
public:
    explicit AppendSuffix(std::string suffix) noexcept
        : _suffix(std::move(suffix))
    {
    }

    void apply(std::string& s) const
    {
        s += _suffix;
    }

private:
    std::string _suffix;
};

class ClearString
{
public:
    void apply(std::string& s) const noexcept
    {
        s.clear();
    }
};

class CaptureStringAddress
{
public:
    explicit CaptureStringAddress(const std::string*& out_addr) noexcept
        : _out_addr(out_addr)
    {
    }

    void apply(std::string& s) const noexcept
    {
        _out_addr = &s;
    }

private:
    const std::string*& _out_addr;
};

class ReplaceWithFixedValue
{
public:
    explicit ReplaceWithFixedValue(std::string value) noexcept
        : _value(std::move(value))
    {
    }

    void apply(std::string& s) const
    {
        s = _value;
    }

private:
    std::string _value;
};
} // namespace

TEST(RiffStringPipelineTest, EmptyStringPipelineLeavesValueUnchanged)
{
    using namespace riff;

    auto pipeline = create_pipeline<std::string>();
    std::string value{"Hello"};

    run_pipeline(pipeline, value);

    EXPECT_STREQ(value.c_str(), "Hello");
}

TEST(RiffStringPipelineTest, SimpleStringPipeline)
{
    using namespace riff;

    auto pipeline = create_pipeline<std::string>(SetFirstLetterA());
    std::string value{"Hello"};

    run_pipeline(pipeline, value);

    EXPECT_STREQ(value.c_str(), "Aello");
}

TEST(RiffStringPipelineTest, StringPipelineCanAppendSuffix)
{
    using namespace riff;

    auto pipeline = create_pipeline<std::string>(AppendSuffix("_world"));
    std::string value{"Hello"};

    run_pipeline(pipeline, value);

    EXPECT_STREQ(value.c_str(), "Hello_world");
}

TEST(RiffStringPipelineTest, StringPipelineCanClearString)
{
    using namespace riff;

    auto pipeline = create_pipeline<std::string>(ClearString());
    std::string value{"Hello"};

    run_pipeline(pipeline, value);

    EXPECT_TRUE(value.empty());
}

TEST(RiffStringPipelineTest, StringPipelineCanReplaceWholeValue)
{
    using namespace riff;

    auto pipeline = create_pipeline<std::string>(ReplaceWithFixedValue("Riff"));
    std::string value{"Hello"};

    run_pipeline(pipeline, value);

    EXPECT_STREQ(value.c_str(), "Riff");
}

TEST(RiffStringPipelineTest, StringPipelineOperatesOnOriginalReferencedObject)
{
    using namespace riff;

    const std::string* observed_addr{nullptr};
    std::string value{"Hello"};

    auto pipeline = create_pipeline<std::string>(CaptureStringAddress(observed_addr));
    run_pipeline(pipeline, value);

    EXPECT_EQ(observed_addr, &value);
}

TEST(RiffStringPipelineTest, StringPipelineAppliesStagesInOrder)
{
    using namespace riff;

    auto pipeline = create_pipeline<std::string>(
        SetFirstLetterA(), AppendSuffix("_X"), ReplaceWithFixedValue("Final"));

    std::string value{"hello"};

    run_pipeline(pipeline, value);

    // Order matters: last stage should dominate
    EXPECT_STREQ(value.c_str(), "Final");
}
