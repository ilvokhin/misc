#include "stream-stat.hpp"

#include <gtest/gtest.h>

#include <array>
#include <cmath>

namespace {

TEST(stream_stat_test, empty) {
    stream_stat stat;

    EXPECT_TRUE(stat.empty());

    stat.add(1.0f);

    EXPECT_FALSE(stat.empty());
}

TEST(stream_stat_test, same) {
    stream_stat stat;

    for (int i = 0; i < 3; ++i)
        stat.add(1.0f);

    EXPECT_EQ(stat.n(), 3);
    EXPECT_FLOAT_EQ(stat.mean(), 1.0f);
    EXPECT_FLOAT_EQ(stat.min(), 1.0f);
    EXPECT_FLOAT_EQ(stat.max(), 1.0f);
    EXPECT_FLOAT_EQ(stat.var(), 0.0f);
    EXPECT_FLOAT_EQ(stat.stddev(), 0.0f);
}

TEST(stream_stat_test, basic) {
    stream_stat stat;

    std::array vals{-1.0f, 1.0f, 2.0f, 3.0f};
    for (float val: vals)
        stat.add(val);

    EXPECT_EQ(stat.n(), vals.size());
    EXPECT_FLOAT_EQ(stat.mean(), (-1.0f + 1.0f + 2.0f + 3.0f) / 4);
    EXPECT_FLOAT_EQ(stat.min(), -1.0f);
    EXPECT_FLOAT_EQ(stat.max(), 3.0f);

    float mean = stat.mean();
    float var = 0.0f;
    for (float val: vals)
        var += (val - mean) * (val - mean);
    var /= vals.size();

    EXPECT_FLOAT_EQ(stat.var(), var);
    EXPECT_FLOAT_EQ(stat.stddev(), std::sqrt(var));
}

}
