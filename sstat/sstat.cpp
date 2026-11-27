#include <algorithm>
#include <iostream>
#include <cassert>
#include <cstddef>
#include <limits>
#include <print>
#include <cmath>

// Implementation of Welford's online algorithm.
class stream_stat {
public:
    void add(float value) {
        ++n_;
        const float prev_mean = mean();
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

    float mean() const {
        return mean_;
    }

    float min() const {
        assert(!empty());
        return min_;
    }

    float max() const {
        assert(!empty());
        return max_;
    }

    float var() const {
        assert(!empty());
        return m2_ / n_;
    }

    float stddev() const {
        return std::sqrt(var());
    }

private:
    static constexpr float inf = std::numeric_limits<float>::max();

    size_t n_{0};
    float mean_{0.f};
    float m2_{0.f};
    float min_{+inf};
    float max_{-inf};
};

int main() {
    stream_stat stat;
    float value{0.f};

    while (std::cin >> value)
        stat.add(value);

    if (stat.empty()) {
        std::print(stderr, "Data stream is empty!\n");
        return 1;
    }

    std::print(
        "N: {}\n"
        "Min: {}\n"
        "Max: {}\n"
        "Mean: {}\n"
        "Var: {}\n"
        "Stddev: {}\n",
        stat.n(),
        stat.min(),
        stat.max(),
        stat.mean(),
        stat.var(),
        stat.stddev()
    );

    return 0;
}
