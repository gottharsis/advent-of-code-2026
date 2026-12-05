#include "lib/main.hpp"

int part1(std::string_view) { return 0; }
int part2(std::string_view) { return 0; }

constexpr std::string_view example = R"()";

TEST_CASE("part 1") {
    CHECK(part1(example) == 0);
}

TEST_CASE("part 2") {
    CHECK(part2(example) == 0);
}

AOC_MAIN(part1, part2)
