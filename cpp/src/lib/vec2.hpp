#pragma once

#include <array>
#include <concepts>
#include <format>
#include <functional>
#include <ostream>
#include <type_traits>
#include <utility>

namespace aoc {
template <typename T>
concept Numeric = (std::integral<T> || std::floating_point<T>) && !std::same_as<T, bool>;

template <Numeric T>
struct Vec2 {
    T first;
    T second;

    constexpr Vec2() = default;
    constexpr Vec2(T x, T y) : first(std::move(x)), second(std::move(y)) {}

    // implicit constructor from any 2-tuple
    template <typename Tuple>
        requires(!std::same_as<std::remove_cvref_t<Tuple>, Vec2>)
                    && (std::tuple_size_v<std::remove_cvref_t<Tuple>> == 2)
                    && std::convertible_to<std::tuple_element_t<0, std::remove_cvref_t<Tuple>>, T>
                    && std::convertible_to<std::tuple_element_t<1, std::remove_cvref_t<Tuple>>, T>
    constexpr Vec2(Tuple t)
        : first{static_cast<T>(std::get<0>(std::forward<Tuple>(t)))},
          second{static_cast<T>(std::get<1>(std::forward<Tuple>(t)))} {}

    // 1. Same-type or convertible +=
    template <Numeric U>
    constexpr Vec2& operator+=(const Vec2<U>& rhs) {
        first += static_cast<T>(rhs.first);
        second += static_cast<T>(rhs.second);
        return *this;
    }

    // 2. Mixed-type + (e.g., Vec2<int> + Vec2<double> -> Vec2<double>)
    template <Numeric U>
    friend constexpr auto operator+(const Vec2<T>& lhs, const Vec2<U>& rhs) {
        using R = std::common_type_t<T, U>;
        return Vec2<R>{
            static_cast<R>(lhs.first) + static_cast<R>(rhs.first),
            static_cast<R>(lhs.second) + static_cast<R>(rhs.second)
        };
    }

    // Scalar mult / division

    // 1. Compound assignment: vec *= scalar (mutates in place, keeps type T)
    template <Numeric U>
    constexpr Vec2& operator*=(const U& scalar) noexcept {
        first = static_cast<T>(first * scalar);
        second = static_cast<T>(second * scalar);
        return *this;
    }

    // 2. Binary multiplication: vec * scalar (promotes to common_type_t<T, U>)
    template <Numeric U>
    friend constexpr auto operator*(const Vec2<T>& lhs, const U& rhs) noexcept {
        using R = std::common_type_t<T, U>;
        return Vec2<R>{
            static_cast<R>(lhs.first) * static_cast<R>(rhs),
            static_cast<R>(lhs.second) * static_cast<R>(rhs)
        };
    }

    // 3. Commutative multiplication: scalar * vec (promotes to common_type_t<U, T>)
    template <Numeric U>
    friend constexpr auto operator*(const U& lhs, const Vec2<T>& rhs) noexcept {
        using R = std::common_type_t<U, T>;
        return Vec2<R>{
            static_cast<R>(lhs) * static_cast<R>(rhs.first),
            static_cast<R>(lhs) * static_cast<R>(rhs.second)
        };
    }

    // 1. Compound assignment: vec /= scalar (mutates in place, keeps type T)
    template <Numeric U>
    constexpr Vec2& operator/=(const U& scalar) noexcept {
        first = static_cast<T>(first / scalar);
        second = static_cast<T>(second / scalar);
        return *this;
    }

    // 2. Binary division: vec / scalar (promotes to common_type_t<T, U>)
    template <Numeric U>
    friend constexpr auto operator/(const Vec2<T>& lhs, const U& rhs) noexcept {
        using R = std::common_type_t<T, U>;
        return Vec2<R>{
            static_cast<R>(lhs.first) / static_cast<R>(rhs),
            static_cast<R>(lhs.second) / static_cast<R>(rhs)
        };
    }

    // --- Subtraction ---
    template <Numeric U>
    constexpr Vec2& operator-=(const Vec2<U>& rhs) {
        first -= static_cast<T>(rhs.first);
        second -= static_cast<T>(rhs.second);
        return *this;
    }

    // mixed-type subtraction
    template <Numeric U>
    friend constexpr auto operator-(const Vec2<T>& lhs, const Vec2<U>& rhs) {
        using R = std::common_type_t<T, U>;
        return Vec2<R>{
            static_cast<R>(lhs.first) - static_cast<R>(rhs.first),
            static_cast<R>(lhs.second) - static_cast<R>(rhs.second)
        };
    }

    // --- Unary Negation (-v) ---
    constexpr Vec2 operator-() const
        requires std::signed_integral<T> || std::floating_point<T>
    {
        return Vec2{-first, -second};
    }

    bool operator==(const Vec2&) const = default;

    friend std::ostream& operator<<(std::ostream& os, const Vec2& v) {
        return os << '(' << v.first << ", " << v.second << ')';
    }

    template <std::size_t I, class Self>
    constexpr auto&& get(this Self&& self) {
        static_assert(I < 2);
        if constexpr (I == 0)
            return std::forward<Self>(self).first;
        else
            return std::forward<Self>(self).second;
    }
};

namespace directions {
using Pos = Vec2<int>;
constexpr const Pos UP{-1, 0};
constexpr const Pos DOWN = {1, 0};
constexpr const Pos LEFT{0, -1};
constexpr const Pos RIGHT{0, 1};

constexpr const Pos NORTH = UP;
constexpr const Pos SOUTH = DOWN;
constexpr const Pos EAST = RIGHT;
constexpr const Pos WEST = LEFT;

constexpr const std::array<Pos, 4> CARDINALS{UP, DOWN, LEFT, RIGHT};

}  // namespace directions

}  // namespace aoc

template <aoc::Numeric T>
struct std::formatter<aoc::Vec2<T>> : std::formatter<T> {
    // Inherits parse() from std::formatter<T>, so specifiers like {:.2f} work automatically!

    template <typename FormatContext>
    auto format(const aoc::Vec2<T>& v, FormatContext& ctx) const {
        auto out = ctx.out();
        out = std::format_to(out, "(");
        out = std::formatter<T>::format(v.first, ctx);
        out = std::format_to(out, ", ");
        out = std::formatter<T>::format(v.second, ctx);
        return std::format_to(out, ")");
    }
};

template <class T>
struct std::tuple_size<aoc::Vec2<T>> : std::integral_constant<std::size_t, 2> {};

template <std::size_t I, class T>
struct std::tuple_element<I, aoc::Vec2<T>> {
    static_assert(I < 2);
    using type = T;
};
