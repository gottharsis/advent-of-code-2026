#include "shared_tests.hpp"

#include <ranges>

#include "common.hpp"

namespace aoc {

std::expected<SharedCases, std::string> parse_test_cases(std::string_view text) {
    SharedCases result;
    auto* cases = &result.first;
    bool is_part1 = true;

    std::string input_buf;
    for (auto line_range : text | std::views::split('\n')) {
        const auto line = trim_end(std::string_view{line_range});
        // allow blank lines between cases
        if (input_buf.empty() && line.empty()) {
            continue;
        } else if (line.starts_with("---")) {
            if (!input_buf.empty() || !is_part1) {
                return std::unexpected("Malformed input near '---'");
            }
            is_part1 = false;
            cases = &result.second;
        } else if (line.starts_with('=')) {
            const auto answer = trim(line.substr(1));
            if (answer.empty()) {
                return std::unexpected(std::format("Missing answer: '{}'", line));
            }
            cases->push_back({std::string(trim(input_buf)), std::string(answer)});
            input_buf.clear();
        } else {
            if (!input_buf.empty()) input_buf += '\n';
            input_buf += line;
        }
    }

    if (!trim(input_buf).empty()) {
        return std::unexpected(std::format("Input has no answer line:\n{}", trim(input_buf)));
    }
    return result;
}

std::string format_input(std::string_view input) {
    if (!input.contains('\n')) return std::string(input);

    std::string out;
    for (auto line : input | std::views::split('\n')) {
        out += "\n\t";
        out += std::string_view{line};
    }
    return out;
}

}  // namespace aoc
