#pragma once
#include <algorithm>
#include <concepts>
#include <cstdint>
#include <functional>
using i64 = std::int64_t;

// Source - https://stackoverflow.com/a/65675200
// Posted by s3cur3
// Retrieved 2026-12-03, License - CC BY-SA 4.0

#include <optional>
#include <ranges>
#include <string_view>
#include <vector>

namespace aoc {

constexpr std::string_view trim(std::string_view sv) noexcept {
    constexpr std::string_view ws = " \t\n\r\f\v";
    const auto first = sv.find_first_not_of(ws);
    if (first == std::string_view::npos) return {};
    return sv.substr(first, sv.find_last_not_of(ws) - first + 1);
}

constexpr std::string_view trim_end(std::string_view sv) noexcept {
    constexpr std::string_view ws = " \t\n\r\f\v";
    const auto last = sv.find_last_not_of(ws);
    if (last == std::string_view::npos) return {};
    return sv.substr(0, last + 1);
}

template <typename SplitPat>
constexpr auto sv_split(std::string_view sv, SplitPat&& pat) {
    return sv | std::views::split(std::forward<SplitPat>(pat))
           | std::views::transform([](auto s) { return std::string_view(s); });
}

template <typename F, typename SplitPat>
    requires std::invocable<F, std::string_view>
constexpr auto sv_split_map(std::string_view sv, SplitPat&& pat, F&& transform_func) {
    return sv_split(sv, pat) | std::views::transform(std::forward<F>(transform_func))
           | std::ranges::to<std::vector>();
}

constexpr auto trim_lines(std::string_view sv) { return sv_split_map(sv, '\n', std::identity{}); }

}  // namespace aoc
