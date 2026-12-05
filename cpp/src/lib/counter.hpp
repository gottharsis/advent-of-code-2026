#pragma once
#include <algorithm>
#include <concepts>
#include <cstdint>
#include <functional>
#include <ranges>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

namespace aoc {

struct TransparentStringHash {
    using is_transparent = void;
    std::size_t operator()(std::string_view sv) const noexcept {
        return std::hash<std::string_view>{}(sv);
    }
};

template <
    typename T,
    typename Hash = std::conditional_t<
        std::convertible_to<T, std::string_view>, TransparentStringHash, std::hash<T>>,
    typename Equal = std::equal_to<>>
class Counter {
    std::unordered_map<T, std::size_t, Hash, Equal> counts_;

   public:
    Counter() = default;

    // 1. Constrain R so std::ranges::to's dummy probe succeeds cleanly!
    template <std::ranges::input_range R>
        requires std::constructible_from<T, std::ranges::range_reference_t<R>>
    Counter(std::from_range_t, R&& r) {
        for (auto&& elem : r) {
            ++(*this)[T(std::forward<decltype(elem)>(elem))];
        }
    }

    template <typename K>
        requires std::constructible_from<T, K>
    std::size_t& operator[](K&& key) {
        if (auto it = counts_.find(key); it != counts_.end()) {
            return it->second;
        }
        return counts_.emplace(T(std::forward<K>(key)), 0).first->second;
    }

    template <typename K>
    std::size_t operator[](const K& key) const {
        auto it = counts_.find(key);
        return it != counts_.end() ? it->second : 0;
    }

    auto begin() const { return counts_.begin(); }
    auto end() const { return counts_.end(); }

    std::vector<std::pair<T, std::size_t>> most_common_n(std::size_t n) const {
        std::vector<std::pair<T, std::size_t>> top(std::min(n, counts_.size()));

        std::ranges::partial_sort_copy(
            counts_, top, std::ranges::greater{},      // Sort descending
            &std::pair<const T, std::size_t>::second,  // Project by count
            &std::pair<T, std::size_t>::second
        );
        return top;
    }

    std::vector<std::pair<T, std::size_t>> least_common_n(std::size_t n) const {
        std::vector<std::pair<T, std::size_t>> top(std::min(n, counts_.size()));

        std::ranges::partial_sort_copy(
            counts_, top, std::ranges::less{},
            &std::pair<const T, std::size_t>::second,  // Project by count
            &std::pair<T, std::size_t>::second
        );
        return top;
    }
};

// MUST be inside namespace aoc!
template <std::ranges::input_range R>
Counter(std::from_range_t, R&&) -> Counter<std::ranges::range_value_t<R>>;

struct _to_counter_fn {
    template <std::ranges::input_range R>
    friend auto operator|(R&& r, _to_counter_fn) {
        return Counter(std::from_range, std::forward<R>(r));
    }
};

inline constexpr _to_counter_fn to_counter{};

}  // namespace aoc
