#include <algorithm>
#include <lib/grid.hpp>
#include <lib/main.hpp>
#include <lib/vec2.hpp>
#include <ranges>

constexpr const char CORNER = '#';

int part1(std::string_view input) {
    const auto grid = aoc::Grid::parse_multiline_string(input);
    int h = grid.height();
    int w = grid.width();

    const int max_square_size = std::min(h, w);
    const auto is_corner = [&grid](const auto& p) -> bool { return grid[p] == CORNER; };

    int count = 0;
    for (int size = 1; size < max_square_size; ++size) {
        for (int top = 0; top + size < h; top++) {
            for (int left = 0; left + size < w; left++) {
                auto corners = std::views::cartesian_product(
                    std::array{top, top + size}, std::array{left, left + size}
                );
                if (std::ranges::all_of(corners, is_corner)) {
                    ++count;
                }
            }
        }
    }

    return count;
}

TEST_CASE("part1") {
    CHECK(
        part1(
            R"(#####
#####
#####
#####
#####)"
        )
        == 30

    );
}
int part2(std::string_view input) {
    const auto grid = aoc::Grid::parse_multiline_string(input);
    const auto [h, w] = grid.dims();

    const auto is_corner = [&grid](const auto& p) -> bool {
        return grid.is_valid_pos(p) && grid[p] == CORNER;
    };
    const auto flip = [](auto p) {
        const auto [a, b] = p;
        return aoc::Vec2{b, -a};
    };

    int count = 0;

    for (auto [topleft, topleft_ch] : grid.iter_row_major()) {
        if (topleft_ch != CORNER) {
            continue;
        }
        for (auto [topright, topright_ch] : grid.iter_row_major(topleft + aoc::Vec2{0, 1})) {
            if (topright_ch != CORNER) {
                continue;
            }

            auto right_delta = topright - topleft;
            auto down_delta = flip(right_delta);

            auto bottomright = topright + down_delta;
            auto bottomleft = topleft + down_delta;

            if (is_corner(bottomright) && is_corner(bottomleft)) {
                count++;
            }
        }
    }
    return count;
}

AOC_MAIN(part1, part2)
