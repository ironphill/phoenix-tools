// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#include <iostream>

#include <gtest/gtest.h>

#include <riffcore/variant_db.h>

// VariantDB: Basic insertion
TEST(VariantDBTest, TryEmplace_InsertNew)
{
    using key_t = std::string;
    // using value_t = std::variant<riff::img::Image, std::string, int, double, bool>;
    using value_t = std::variant<std::string, int, double, bool>;

    riff::VariantDB<key_t, value_t> db;

    bool inserted = db.try_emplace<int>("a", 42);
    EXPECT_TRUE(inserted);

    auto* val = db.get_if<int>("a");
    ASSERT_NE(val, nullptr);
    EXPECT_EQ(*val, 42);
}

TEST(VariantDBTest, TryEmplace_String_InsertNew)
{
    using key_t = std::string;
    using value_t = std::variant<std::string, int, double, bool>;

    riff::VariantDB<key_t, value_t> db;

    bool insertedString = db.try_emplace<std::string>("a", "hello");

    EXPECT_TRUE(insertedString);

    auto* stringVal = db.get_if<std::string>("a");
    ASSERT_NE(stringVal, nullptr);
    EXPECT_EQ(*stringVal, "hello");
}

// VariantDB: No overwrite on try_emplace
TEST(VariantDBTest, TryEmplace_NoOverwrite)
{
    using key_t = std::string;
    // FT CMNTD using value_t = std::variant<riff::img::Image, std::string, int, double, bool>;
    using value_t = std::variant<std::string, int, double, bool>;

    riff::VariantDB<key_t, value_t> db;

    db.try_emplace<int>("a", 1);
    bool inserted = db.try_emplace<int>("a", 2);

    EXPECT_FALSE(inserted);

    auto* val = db.get_if<int>("a");
    ASSERT_NE(val, nullptr);
    EXPECT_EQ(*val, 1); // should remain unchanged
}

// VariantDB: Insert_or_assign overwrite
TEST(VariantDBTest, InsertOrAssign_Overwrite)
{
    using key_t = std::string;
    // using value_t = std::variant<riff::img::Image, std::string, int, double, bool>;
    using value_t = std::variant<std::string, int, double, bool>;

    riff::VariantDB<key_t, value_t> db;

    db.insert_or_assign<int>("a", 1);
    db.insert_or_assign<int>("a", 2);

    auto* val = db.get_if<int>("a");
    ASSERT_NE(val, nullptr);
    EXPECT_EQ(*val, 2);
}

// VariantDB: Different types
TEST(VariantDBTest, MultipleTypes)
{
    using key_t = std::string;
    // using value_t = std::variant<riff::img::Image, std::string, int, double, bool>;
    using value_t = std::variant<std::string, int, double, bool>;

    riff::VariantDB<key_t, value_t> db;

    db.insert_or_assign<int>("i", 10);
    db.insert_or_assign<double>("d", 3.14);
    db.insert_or_assign<std::string>("s", "hello");
    db.insert_or_assign<bool>("b", true);

    EXPECT_EQ(*db.get_if<int>("i"), 10);
    EXPECT_DOUBLE_EQ(*db.get_if<double>("d"), 3.14);
    EXPECT_EQ(*db.get_if<std::string>("s"), "hello");
    EXPECT_EQ(*db.get_if<bool>("b"), true);
}

// VariantDB: Visit
TEST(VariantDBTest, VisitWorks)
{
    using key_t = std::string;
    // using value_t = std::variant<riff::img::Image, std::string, int, double, bool>;
    using value_t = std::variant<std::string, int, double, bool>;

    riff::VariantDB<key_t, value_t> db;

    db.insert_or_assign<int>("x", 7);

    bool called = false;

    bool ok = db.visit("x",
                       [&](auto& value)
                       {
                           called = true;

                           using T = std::decay_t<decltype(value)>;

                           if constexpr (std::is_same_v<T, int>)
                           {
                               EXPECT_EQ(value, 7);
                           }
                           else
                           {
                               FAIL() << "Unexpected type visited";
                           }
                       });

    EXPECT_TRUE(ok);
    EXPECT_TRUE(called);
}

// VariantDB: Missing key behavior
TEST(VariantDBTest, MissingKey)
{
    using key_t = std::string;
    using value_t = std::variant<std::string, int, double, bool>;

    riff::VariantDB<key_t, value_t> db;

    EXPECT_EQ(db.get_if<int>("missing"), nullptr);
    EXPECT_FALSE(db.contains("missing"));
    EXPECT_FALSE(db.erase("missing"));
}

// VariantDB: Size / clear
TEST(VariantDBTest, SizeAndClear)
{
    using key_t = std::string;
    using value_t = std::variant<int>;

    riff::VariantDB<key_t, value_t> db;

    db.insert_or_assign<int>("a", 1);
    db.insert_or_assign<int>("b", 2);

    EXPECT_EQ(db.size(), 2);

    db.clear();

    EXPECT_EQ(db.size(), 0);
}
