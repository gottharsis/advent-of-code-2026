#pragma once
// Test cases shared with the Rust solutions, read from tests/dayNN.txt.
//
// Each case is its input lines followed by an `= answer` line, and a `---` line separates part 1
// cases from part 2 cases. Inputs are trimmed, matching what `aoc::run` passes to the solutions.

#include <doctest/doctest.h>

#include <expected>
#include <filesystem>
#include <format>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "input.hpp"

namespace aoc {

struct TestCase {
    std::string input;
    std::string output;
};

using SharedCases = std::pair<std::vector<TestCase>, std::vector<TestCase>>;

std::expected<SharedCases, std::string> parse_test_cases(std::string_view text);

// Multi-line inputs start on a new line with each line tab-indented; single-line ones are unchanged.
std::string format_input(std::string_view input);

// CHECKs every case (non-fatal, so all failures are reported), comparing answers as strings.
template <class F>
void check_cases(int part, F&& f, const std::vector<TestCase>& cases) {
    for (const auto& tc : cases) {
        INFO("part ", part, ", input: ", format_input(tc.input));
        CHECK(std::format("{}", f(tc.input)) == tc.output);
    }
}

template <class F>
void run_shared_cases(const std::string& path, int part, F&& f) {
    if (!std::filesystem::exists(path)) {
        MESSAGE("no shared test file at ", path, "; skipping");
        return;
    }
    const auto parsed = parse_test_cases(read_file(path));
    if (!parsed) {
        FAIL("couldn't parse ", path, ": ", parsed.error());
        return;
    }
    check_cases(part, f, part == 1 ? parsed->first : parsed->second);
}

}  // namespace aoc
