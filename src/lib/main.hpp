#pragma once
#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest/doctest.h>

#include <charconv>
#include <print>
#include <string_view>

#include "common.hpp"  // IWYU pragma: export
#include "input.hpp"

namespace aoc {
constexpr std::string_view trim(std::string_view sv) noexcept {
    constexpr std::string_view ws = " \t\n\r\f\v";
    const auto first = sv.find_first_not_of(ws);
    if (first == std::string_view::npos) return {};
    return sv.substr(first, sv.find_last_not_of(ws) - first + 1);
}
template <class P1, class P2>
int run(int argc, char **argv, const char *path, P1 part1, P2 part2) {
    doctest::Context context(argc, argv);
    const int failed = context.run();
    if (failed || context.shouldExit()) return failed;

    const auto input_s = std::string(read_file(path));
    const auto input_trimmed = trim(input_s);
    std::println("part 1: {}", part1(input_trimmed));
    std::println("part 2: {}", part2(input_trimmed));
    return 0;
}

constexpr std::optional<int> to_int(std::string_view sv) {
    int value{};
    const auto *end = sv.data() + sv.size();

    // Attempt conversion
    auto [ptr, ec] = std::from_chars(sv.data(), end, value);

    // Check for no errors AND ensure the entire string_view was consumed
    if (ec == std::errc{} && ptr == end) {
        return value;
    }
    return std::nullopt;
}

}  // namespace aoc

// Use once, at the bottom of each day.
#define AOC_MAIN(part1, part2) \
    int main(int argc, char **argv) { return aoc::run(argc, argv, INPUT_PATH, part1, part2); }
