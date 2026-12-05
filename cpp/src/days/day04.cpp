#include <functional>
#include <optional>
#include <ranges>
#include <utility>

#include "lib/common.hpp"
#include "lib/main.hpp"

std::optional<std::string> find_pattern(const std::string_view barcode, std::size_t size) {
    std::string pattern(size, '?');

    for (auto [i, barcode_char] : barcode | std::views::enumerate) {
        auto j = i % size;
        // match, no worries -- perfect or barcode has wildcard
        if (pattern[j] == barcode_char || barcode_char == '?') {
            continue;
        }

        // no predetermined character, assign
        if (pattern[j] == '?') {
            pattern[j] = barcode_char;
            continue;
        }

        // else, we have a mismatch
        return std::nullopt;
    }
    return pattern;
}

std::size_t cost(std::string_view barcode) {
    for (std::size_t size = 1; size <= barcode.length(); ++size) {
        if (auto pat = find_pattern(barcode, size); pat) {
            logging::debug("For input {} found pattern {}", barcode, *pat);
            return size;
        }
    }
    std::unreachable(); // size == length always matches, for non-empty input
}

std::size_t part1(std::string_view input) {
    return std::ranges::fold_left(
        aoc::trim_lines(input) | std::views::transform(cost), std::size_t{0}, std::plus{}
    );
}
/*
 * The input isn't that large, around 24k characters. We can brute force it.
 */
std::size_t part2(std::string_view input) {
    auto concat = input | std::views::filter([](char c) { return c != '\n'; })
                  | std::ranges::to<std::string>();
    return cost(concat);
}

TEST_CASE("part 1") {
    CHECK(cost("rgbrgbrgb") == 3);
    CHECK(cost("?rv") == 2);
    CHECK(cost("o??v???y") == 5);
    CHECK(cost("??bg?v??") == 4);
    CHECK(cost("??b?????") == 1);
}

TEST_CASE("part 2") {}

AOC_MAIN(part1, part2)
