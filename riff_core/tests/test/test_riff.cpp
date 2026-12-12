// Copyright (c) 2026 Felix Tsipis
// SPDX-License-Identifier: MIT

#include <iostream>

#include <gtest/gtest.h>

int main(int argc, char** argv)
{
    std::cout << "hello unit tests" << std::endl;
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
