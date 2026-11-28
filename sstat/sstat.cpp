#include "stream_stat.hpp"

#include <string_view>
#include <iostream>
#include <charconv>
#include <string>
#include <cctype>
#include <print>

namespace {

const char* remove_leading_spaces(const char* beg, const char* end) {
    while (beg < end && std::isspace(*beg))
        ++beg;
    return beg;
}

}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    stream_stat stat;

    for (std::string line; std::getline(std::cin, line); ) {
        const char* beg = line.data();
        const char* end = beg + line.size();

        while (beg < end) {
            beg = remove_leading_spaces(beg, end);
            double value{0.0};
            auto [next, ec] = std::from_chars(beg, end, value);
            if (ec != std::errc()) {
                std::print(
                    stderr,
                    "Couldn't not parse value from line: '{}'.\n",
                    std::string_view{beg, end}
                );
                return 1;
            }
            stat.add(value);
            beg = next + 1;
        }
    }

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
