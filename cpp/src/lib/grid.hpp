#pragma once

#include <concepts>
#include <cstddef>
#include <lib/common.hpp>
#include <lib/vec2.hpp>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace aoc {
template <typename T>
concept IntegralValue = std::integral<std::remove_cvref_t<T>>;

template <class P>
concept IntPair = requires {
    requires std::tuple_size<P>::value == 2;
} && IntegralValue<std::tuple_element_t<0, P>> && IntegralValue<std::tuple_element_t<1, P>>;

class Grid {
    const std::size_t width_, height_;
    std::vector<char> chars_;

    template <std::integral T>
    static constexpr std::size_t wrap(T i, std::size_t n) {
        if constexpr (std::signed_integral<T>) {
            auto m = static_cast<std::intmax_t>(n);
            auto r = static_cast<std::intmax_t>(i) % m;
            return static_cast<std::size_t>(r < 0 ? r + m : r);
        } else {
            return static_cast<std::size_t>(i % n);
        }
    }

    /** Covers r in [r0, r1) and c in [c0, c1) */
    constexpr auto iter_(
        this auto& self, std::size_t r0, std::size_t c0, std::size_t r1, std::size_t c1
    ) {
        using Ref = std::ranges::range_reference_t<decltype((self.chars_))>;

        return std::views::cartesian_product(std::views::iota(r0, r1), std::views::iota(c0, c1))
               | std::views::transform([&self](auto pos) {
                     return Cell<Ref>{Vec2<std::size_t>{pos}, self[pos]};
                 });
    }

    inline constexpr std::size_t idx_(std::size_t r, std::size_t c) { return r * width_ + c; }

   public:
    template <typename Ref>
    struct Cell {
        Vec2<std::size_t> pos;
        Ref value;
    };

    explicit Grid(size_t w, size_t h, std::vector<char> chars)
        : width_(w), height_(h), chars_(std::move(chars)) {}

    template <IntPair Pos>
    constexpr bool is_valid_pos(Pos pos) const {
        const auto [r, c] = pos;
        return 0 <= r && r < height_ && 0 <= c && c < width_;
    }

    constexpr auto& operator[](this auto& self, std::size_t row, std::size_t col) noexcept {
        return self.chars_[row * self.width_ + col];
    }

    template <IntPair Pos>
    constexpr auto& operator[](this auto& self, Pos pos) noexcept {
        auto [a, b] = pos;
        return self[static_cast<std::size_t>(a), static_cast<std::size_t>(b)];
    }

    template <IntPair Pos>
    constexpr auto& at(this auto& self, Pos pos) {
        if (!self.is_valid_pos(pos)) {
            throw std::out_of_range{std::format("Invalid position {}", pos)};
        }

        return self[pos];
    }

    template <std::integral R, std::integral C>
    constexpr auto& wrapping_at(this auto& self, R row, C col) {
        return self[wrap(row, self.height_), wrap(col, self.width_)];
    }

    constexpr static Grid parse_multiline_string(std::string_view sv) {
        auto lines = trim(sv) | std::ranges::views::split('\n')
                     | std::views::transform([](auto&& r) { return std::string_view(r); })
                     | std::ranges::to<std::vector<std::string_view>>();
        const auto width = lines[0].length();
        const auto height = lines.size();
        std::vector<char> cells = lines | std::views::join | std::ranges::to<std::vector<char>>();

        return Grid{width, height, cells};
    }

    constexpr size_t width() const { return width_; }
    constexpr size_t height() const { return height_; }

    constexpr std::pair<std::size_t, std::size_t> dims() const {
        return std::make_pair(width_, height_);
    }

    /**
     * Iterates in row-major order. Can be used like
     * for (const auto [pos, value_ref]: grid.iter_row_major()) { ... }
     */
    constexpr auto iter_row_major(this auto& self) {
        return self.iter_(0, 0, self.height_, self.width_);
    }

    /**
     * Iterate over the subgrid bounded by topleft and bottomright (inclusive)
     */
    template <IntPair Pos>
    constexpr auto iter_row_major(this auto& self, Pos topleft, Pos bottomright) {
        auto [top, left] = topleft;
        auto [bottom, right] = bottomright;

        if (bottom > top || left > right) {
            throw std::invalid_argument{std::format(
                "In iter_row_major: Invalid coordinates topleft = {} bottomright={}", topleft,
                bottomright
            )};
        }

        if (!is_valid_pos(topleft) || !is_valid_pos(bottomright)) {
            return self.iter_(0, 0, 0, 0);
        }

        return self.iter_(top, left, bottom + 1, right + 1);
    }

    /** Iterate over subgrid bounded by topleft (inclusive) */
    template <IntPair Pos>
    constexpr auto iter_row_major(this auto& self, Pos topleft) {
        auto [top, left] = topleft;

        if (!self.is_valid_pos(topleft)) {
            return self.iter_(0, 0, 0, 0);
        }

        return self.iter_(top, left, self.height_, self.width_);
    }
};

}  // namespace aoc
