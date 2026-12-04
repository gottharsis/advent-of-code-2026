#pragma once
#include <cstdint>
using i64 = std::int64_t;

// Source - https://stackoverflow.com/a/65675200
// Posted by s3cur3
// Retrieved 2026-12-03, License - CC BY-SA 4.0

#include <optional>
#include <string_view>

namespace aoc {

constexpr std::string_view trim(std::string_view sv) noexcept {
    constexpr std::string_view ws = " \t\n\r\f\v";
    const auto first = sv.find_first_not_of(ws);
    if (first == std::string_view::npos) return {};
    return sv.substr(first, sv.find_last_not_of(ws) - first + 1);
}
}  // namespace aoc
