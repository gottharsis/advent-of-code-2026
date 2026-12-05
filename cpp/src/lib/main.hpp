#pragma once
#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest/doctest.h>

#include <charconv>
#include <chrono>
#include <iostream>
#include <print>
#include <string_view>

#include "common.hpp"  // IWYU pragma: export
#include "input.hpp"
#include "log_helper.hpp"
#include "shared_tests.hpp"

// Support for logging -- will pritn debug logs on failed test
struct LogDump : doctest::IReporter {
    explicit LogDump(const doctest::ContextOptions&) {}

    void test_case_start(const doctest::TestCaseData&) override { logging::buffer.str(""); }
    void test_case_end(const doctest::CurrentTestCaseStats& s) override {
        if (!s.testCaseSuccess && !logging::buffer.str().empty())
            std::cerr << "--- logs ---\n" << logging::buffer.str();
    }

    void report_query(const doctest::QueryData&) override {}
    void test_run_start() override {}
    void test_run_end(const doctest::TestRunStats&) override {}
    void test_case_reenter(const doctest::TestCaseData&) override {}
    void test_case_exception(const doctest::TestCaseException&) override {}
    void subcase_start(const doctest::SubcaseSignature&) override {}
    void subcase_end() override {}
    void log_assert(const doctest::AssertData&) override {}
    void log_message(const doctest::MessageData&) override {}
    void test_case_skipped(const doctest::TestCaseData&) override {}
};

REGISTER_LISTENER("log_dump", 1, LogDump);

namespace aoc {

template <class F>
void time_run(std::string_view label, F&& f, std::string_view input) {
    const auto start = std::chrono::steady_clock::now();
    const auto result = f(input);
    const std::chrono::duration<double, std::milli> ms = std::chrono::steady_clock::now() - start;

    std::println("{}: {}  ({:.3f} ms)", label, result, ms.count());
}
template <class P1, class P2>
int run(int argc, char** argv, const char* path, P1 part1, P2 part2) {
    doctest::Context context(argc, argv);
    const int failed = context.run();
    if (failed || context.shouldExit()) return failed;

    const auto input_s = std::string(read_file(path));
    const auto input_trimmed = trim(input_s);
    time_run("part1", part1, input_trimmed);
    time_run("part2", part2, input_trimmed);
    return 0;
}

constexpr std::optional<int> to_int(std::string_view sv) {
    int value{};
    const auto* end = sv.data() + sv.size();

    // Attempt conversion
    auto [ptr, ec] = std::from_chars(sv.data(), end, value);

    // Check for no errors AND ensure the entire string_view was consumed
    if (ec == std::errc{} && ptr == end) {
        return value;
    }
    return std::nullopt;
}

}  // namespace aoc

// Use once, at the bottom of each day. Also registers the shared test cases from tests/dayNN.txt.
#define AOC_MAIN(part1, part2)                                                                \
    TEST_CASE("shared part 1") { aoc::run_shared_cases(TESTS_PATH, 1, part1); }               \
    TEST_CASE("shared part 2") { aoc::run_shared_cases(TESTS_PATH, 2, part2); }               \
    int main(int argc, char** argv) { return aoc::run(argc, argv, INPUT_PATH, part1, part2); }
