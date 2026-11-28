#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <limits>
#include <cmath>

// Implementation of Welford's online algorithm.
class stream_stat {
public:
    void add(double value) {
        ++n_;
        const double prev_mean = mean();
        mean_ += (value - prev_mean) / n_;
        m2_ += (value - prev_mean) * (value - mean_);
        min_ = std::min(min_, value);
        max_ = std::max(max_, value);
    }

    bool empty() const {
        return (n_ == 0);
    }

    size_t n() const {
        return n_;
    }

    double mean() const {
        return mean_;
    }

    double min() const {
        assert(!empty());
        return min_;
    }

    double max() const {
        assert(!empty());
        return max_;
    }

    double var() const {
        assert(!empty());
        return m2_ / n_;
    }

    double stddev() const {
        assert(!empty());
        return std::sqrt(var());
    }

private:
    static constexpr double inf = std::numeric_limits<double>::max();

    size_t n_{0};
    double mean_{0.0};
    double m2_{0.0};
    double min_{+inf};
    double max_{-inf};
};
