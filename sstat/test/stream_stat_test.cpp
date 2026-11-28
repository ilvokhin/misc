#include "stream_stat.hpp"

#include <gtest/gtest.h>

#include <array>
#include <cmath>

namespace {

TEST(stream_stat_test, empty) {
    stream_stat stat;

    EXPECT_TRUE(stat.empty());

    stat.add(1.0);

    EXPECT_FALSE(stat.empty());
}

TEST(stream_stat_test, same) {
    stream_stat stat;

    for (int i = 0; i < 3; ++i)
        stat.add(1.0);

    EXPECT_EQ(stat.n(), 3);
    EXPECT_DOUBLE_EQ(stat.mean(), 1.0);
    EXPECT_DOUBLE_EQ(stat.min(), 1.0);
    EXPECT_DOUBLE_EQ(stat.max(), 1.0);
    EXPECT_DOUBLE_EQ(stat.var(), 0.0);
    EXPECT_DOUBLE_EQ(stat.stddev(), 0.0);
}

TEST(stream_stat_test, basic) {
    stream_stat stat;

    std::array vals{-1.0, 1.0, 2.0, 3.0};
    for (double val: vals)
        stat.add(val);

    EXPECT_EQ(stat.n(), vals.size());
    EXPECT_DOUBLE_EQ(stat.mean(), (-1.0 + 1.0 + 2.0 + 3.0) / 4);
    EXPECT_DOUBLE_EQ(stat.min(), -1.0);
    EXPECT_DOUBLE_EQ(stat.max(), 3.0);

    double mean = stat.mean();
    double var = 0.0;
    for (double val: vals)
        var += (val - mean) * (val - mean);
    var /= vals.size();

    EXPECT_DOUBLE_EQ(stat.var(), var);
    EXPECT_DOUBLE_EQ(stat.stddev(), std::sqrt(var));
}

}
