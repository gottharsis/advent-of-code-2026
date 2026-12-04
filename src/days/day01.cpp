#include <lib/counter.hpp>
#include <lib/main.hpp>
#include <ranges>
#include <string>
#include <string_view>

i64 part1(std::string_view input) {
    auto counts = aoc::trim(input) | std::views::split('\n') | std::views::transform([](auto r) {
                      std::string s((std::string_view(r)));
                      return std::stoi(s);
                  })
                  | aoc::to_counter;

    auto most_common = counts.most_common_n(3);
    return std::ranges::fold_left(
        most_common | std::views::keys
            | std::views::transform([](auto r) { return static_cast<i64>(r); }),
        i64{1}, std::multiplies<i64>{}
    );
}
i64 part2(std::string_view input) {
    auto counts = aoc::trim(input) | std::views::split('\n')
                  | std::views::transform([](auto&& r) -> i64 {
                        return aoc::to_int(std::string_view(r)).value();
                    })
                  | aoc::to_counter;

    auto most_common = counts.least_common_n(3);
    return std::ranges::fold_left(
        most_common | std::views::keys
            | std::views::transform([](auto r) { return static_cast<i64>(r); }),
        i64{1}, std::multiplies<i64>{}
    );

    return 0;
}

constexpr std::string_view example = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76
)";

TEST_CASE("part 1") { CHECK(part1(example) == 186276); }

TEST_CASE("part 2") { CHECK(part2(example) == 193050); }

AOC_MAIN(part1, part2)
