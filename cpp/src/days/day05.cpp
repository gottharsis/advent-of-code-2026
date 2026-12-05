#include <boost/algorithm/string.hpp>
#include <boost/algorithm/string/replace.hpp>
#include <functional>
#include <ranges>
#include <vector>

#include "lib/main.hpp"

constexpr i64 octal(i64 n) {
    i64 result = 0;
    for (i64 mult = 1; n > 0; n /= 8, mult *= 10) {
        result += (n % 8) * mult;
    }
    return result;
}

using ButtonFn = std::function<i64(i64)>;
using intset = std::unordered_set<i64>;

constexpr auto parse_button(std::string_view text) -> ButtonFn {
    if (text == "bksp") {
        return [](auto n) { return n / 10; };
    }
    if (text == "oct") {
        return octal;
    }

    if (auto pos = text.find("->"); pos != std::string_view::npos) {
        auto lhs = std::string(text.substr(0, pos));
        auto rhs = std::string(text.substr(pos + 2));

        return [lhs, rhs](auto n) {
            auto s = std::to_string(n);
            boost::replace_all(s, lhs, rhs);
            return aoc::to_int(s);
        };
    }

    if (text.starts_with('*')) {
        const int f = aoc::to_int(text.substr(1));
        return [f](auto n) { return n * f; };
    }
    if (text.starts_with('/')) {
        const int f = aoc::to_int(text.substr(1));
        return [f](auto n) { return n / f; };
    }
    int d = aoc::to_int(text);
    return [d](auto n) { return 10 * n + d; };
}

auto get_buttons_from_input(std::string_view input) {
    return std::views::split(input, ' ')
           | std::views::transform([](auto s) { return std::string_view(s); })
           | std::views::transform([](std::string_view s) { return s.substr(1, s.size() - 2); })
           | std::views::transform(parse_button) | std::ranges::to<std::vector<ButtonFn>>();
}

int part1(std::string_view input) {
    const auto buttons = get_buttons_from_input(input);
    std::unordered_set<i64> seen;
    for (const auto& [b1, b2, b3] : std::views::cartesian_product(buttons, buttons, buttons)) {
        i64 result = b3(b2(b1(0)));
        seen.insert(result);
    }

    return std::ranges::fold_left(seen, 0, std::plus<>{});
}

void dfs(i64 curr, intset& seen, const std::vector<ButtonFn>& buttons) {
    if (auto [_, did_insert] = seen.insert(curr); !did_insert) {
        return;
    }

    for (auto& fn : buttons) {
        i64 next = fn(curr);
        if (next >= 10000) {
            continue;
        }
        dfs(next, seen, buttons);
    }
}

int part2(std::string_view input) {
    auto buttons = get_buttons_from_input(input);
    intset seen;

    dfs(0, seen, buttons);
    return std::ranges::fold_left(seen, 0, std::plus<>{});
}

AOC_MAIN(part1, part2)
