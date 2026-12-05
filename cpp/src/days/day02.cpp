#include <ranges>
#include <stdexcept>

#include "lib/counter.hpp"
#include "lib/main.hpp"

constexpr std::string_view CHARS = "roygbv";

inline int idx(char c) {
    auto v = CHARS.find(c);
    if (v == std::string_view::npos) {
        throw std::runtime_error{std::format("Invalid char '{}'", c)};
    }
    return v;
}

inline int dist(int a, int b) {
    auto d = (6 + b - a) % 6;
    if (d == 0) return 6;
    return d;
}

i64 part1(std::string_view input) {
    std::cout << input << std::endl;
    auto ints = aoc::trim(input) | std::views::transform([](auto c) { return idx(c); });

    i64 total_dist = 0;
    auto curr = 0;
    for (auto i : ints) {
        total_dist += dist(curr, i);
        curr = i;
    }

    return total_dist;
}
int part2(std::string_view input) {
    auto counts = aoc::trim(input) | aoc::to_counter;
    // special case: start at 'r'
    ++counts['r'];

    auto current = 'r';
    i64 total_dist = 0;
    std::array<bool, 6> visited{false};

    for (int _ = 0; _ < 6; ++_) {
        auto count = counts[current];
        if (count == 0) {
            break;
        }
        total_dist += (count - 1) * 6;
        auto n = idx(current);
        visited[n] = true;

        char next = 0;
        int next_dist = 0;
        for (const char ch : CHARS) {
            if (counts[ch] == 0) {
                continue;
            }
            auto n2 = idx(ch);
            if (visited[n2]) {
                continue;
            }
            if (int d = dist(n, n2); d > next_dist) {
                next_dist = d;
                next = ch;
            }
        }

        total_dist += next_dist;
        current = next;
    }

    return total_dist;
}
TEST_CASE("idx") {
    CHECK(idx('r') == 0);
    CHECK(idx('g') == 3);
}

TEST_CASE("dist") {
    CHECK(dist(4, 2) == 4);
    CHECK(dist(0, 0) == 6);
}

TEST_CASE("part 1") {
    CHECK(part1("obbvb") == 16);
    CHECK(part1("roygbv") == 11);
    CHECK(part1("vbgyor") == 30);
    CHECK(part1("vvvvvv") == 35);
}

TEST_CASE("part 2") {
    CHECK(part2("rrbbyy") == 32);
    CHECK(part2("rybryb") == 32);
    CHECK(part2("vrvbvg") == 33);
    CHECK(part2("groovyyoyo") == 55);
    CHECK(part2("roygbvroygbvroygbv") == 103);
}

AOC_MAIN(part1, part2)
