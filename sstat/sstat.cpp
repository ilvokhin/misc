#include "stream-stat.hpp"

#include <iostream>
#include <print>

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
