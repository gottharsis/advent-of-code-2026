#include <format>
#include <queue>
#include <ranges>
#include <regex>
#include <stdexcept>
#include <unordered_map>
#include <variant>

#include "lib/log_helper.hpp"
#include "lib/main.hpp"
#include "lib/vec2.hpp"
#include "z3++.h"

using Pos = aoc::Vec2<int>;

// representatins of the four kinds of facts
struct At {
    std::string node;
    Pos pos;
};

// a = b + delta
struct Delta {
    std::string a;
    std::string b;
    Pos delta;
};

// a is between b and c
struct Between {
    std::string a;
    std::string b;
    std::string c;
};

using Fact = std::variant<At, Delta, Between>;

auto parse_line(std::string_view line) -> Fact {
    static std::regex AT_RE{R"((\w+) is at (\d+),(\d+))"};
    static std::regex DELTA_RE{R"((\w+) is [+]?([-]?\d+),[+]?([-]?\d+) from (\w+))"};
    static std::regex BETWEEN_RE{R"((\w+) is between (\w+) and (\w+))"};

    using svmatch = std::match_results<std::string_view::const_iterator>;
    svmatch match;

    auto parse = [](auto m) {
        std::string_view s{m.first, m.second};
        return aoc::parse_int(s);
    };

    if (std::regex_search(line.begin(), line.end(), match, AT_RE)) {
        return At{match[1].str(), Pos{parse(match[2]), parse(match[3])}};
    }

    if (std::regex_search(line.begin(), line.end(), match, DELTA_RE)) {
        return Delta{match[1].str(), match[4].str(), Pos{parse(match[2]), parse(match[3])}};
    }

    if (std::regex_search(line.begin(), line.end(), match, BETWEEN_RE)) {
        return Between{match[1].str(), match[2].str(), match[3].str()};
    }

    throw std::runtime_error{"Line did not match"};
}

auto try_apply_fact(std::unordered_map<std::string, Pos>& positions, const Fact& fact) {
    // A is between B and C
    if (auto p = std::get_if<Between>(&fact); p) {
        const auto& [a, b, c] = *p;
        const bool a_known = positions.contains(p->a), b_known = positions.contains(p->b),
                   c_known = positions.contains(p->c);

        if (a_known && b_known) {
            // delta = (A - B)
            // C = A + delta = 2*A - B
            positions[c] = 2 * positions[a] - positions[b];
            logging::debug("Assigned {} = {}", c, positions[c]);
            return true;
        }
        // by symmetry
        if (a_known && c_known) {
            positions[b] = 2 * positions[a] - positions[c];
            logging::debug("Assigned {} = {}", b, positions[b]);
            return true;
        }
        if (b_known && c_known) {
            positions[a] = (positions[b] + positions[c]) / 2;
            logging::debug("Assigned {} = {}", a, positions[a]);
            return true;
        }
        return false;
    }

    // a = b + delta
    if (auto p = std::get_if<Delta>(&fact); p) {
        const auto& [a, b, delta] = *p;
        if (auto it = positions.find(a); it != positions.end()) {
            positions[b] = it->second - delta;
            logging::debug("Assigned {} = {}", b, positions[b]);
            return true;
        }
        if (auto it = positions.find(b); it != positions.end()) {
            positions[a] = it->second + delta;
            logging::debug("Assigned {} = {}", a, positions[a]);
            return true;
        }
        return false;
    }

    if (auto ptr = std::get_if<At>(&fact); ptr) {
        positions[ptr->node] = ptr->pos;
        logging::debug("Assigned {} = {}", ptr->node, ptr->pos);
        return true;
    }
    return false;
}

std::vector<std::string> get_literals(const Fact& fact) {
    if (auto p = std::get_if<At>(&fact); p) {
        return std::vector{p->node};
    } else if (auto p = std::get_if<Delta>(&fact); p) {
        return {p->a, p->b};
    } else if (auto p = std::get_if<Between>(&fact); p) {
        return {p->a, p->b, p->c};
    }
    std::unreachable();
}

std::string to_string(const Fact& fact) {
    if (auto p = std::get_if<At>(&fact); p) {
        return std::format("At {}, {}", p->node, p->pos);
    } else if (auto p = std::get_if<Delta>(&fact); p) {
        return std::format("{} = {} + {}", p->a, p->b, p->delta);
    } else if (auto p = std::get_if<Between>(&fact); p) {
        return std::format("{} between {} {}", p->a, p->b, p->c);
    }
    std::unreachable();
}

auto part1(std::string_view input) {
    // vector of (fact, used)
    auto facts = aoc::sv_split(input, '\n') | std::views::transform([](auto line) {
                     return std::make_pair(parse_line(line), false);
                 })
                 | std::ranges::to<std::vector>();

    std::unordered_map<std::string, Pos> positions;

    for (int i = 0; i < 1'000'000 && !positions.contains("SHOVEL"); i++) {
        auto& [fact, used] = facts.at(i % facts.size());
        if (used) continue;
        if (try_apply_fact(positions, fact)) {
            used = true;
        }
    }

    if (auto p = positions.find("SHOVEL"); p != positions.end()) {
        return std::format("{},{}", p->second.first, p->second.second);
    }
    return std::string("NOT FOUND");
}

bool try_resolve_literal(
    std::unordered_map<std::string, Pos>& positions,
    const std::unordered_map<std::string, std::vector<const Fact*>>& lit_to_facts,
    const std::string& literal
) {
    for (const Fact* fact : lit_to_facts.at(literal)) {
        try_apply_fact(positions, *fact);
    }

    return positions.contains(literal);
}

std::string part2(std::string_view input) {
    // vector of (fact, used)
    auto facts = aoc::sv_split_map(input, '\n', parse_line);
    z3::context c;
    z3::solver s(c);

    std::unordered_map<std::string, std::pair<z3::expr, z3::expr>> positions;

    auto get_pos = [&c, &positions](const std::string& literal) {
        if (auto it = positions.find(literal); it != positions.end()) {
            return it->second;
        }
        const auto x = std::format("{}_x", literal);
        const auto y = std::format("{}_y", literal);

        const auto [it, _ok] = positions.emplace(
            literal, std::make_pair(c.real_const(x.c_str()), c.real_const(y.c_str()))
        );
        return it->second;
    };

    for (const auto& fact : facts) {
        if (auto p = std::get_if<At>(&fact); p) {
            const auto& [px, py] = get_pos(p->node);
            const auto [x, y] = p->pos;
            s.add(px == x);
            s.add(py == y);
        } else if (auto p = std::get_if<Between>(&fact); p) {
            const auto& [a, b, c] = *p;
            const auto apos = get_pos(a), bpos = get_pos(b), cpos = get_pos(c);
            s.add(apos.first == (bpos.first + cpos.first) / 2);
            s.add(apos.second == (bpos.second + cpos.second) / 2);
        } else if (auto p = std::get_if<Delta>(&fact); p) {
            const auto& [a, b, delta] = *p;
            const auto apos = get_pos(a), bpos = get_pos(b);
            s.add(apos.first == bpos.first + delta.first);
            s.add(apos.second == bpos.second + delta.second);
        }
    }

    if (s.check() == z3::sat) {
        z3::model m = s.get_model();
        auto xx = m.eval(c.real_const("X_x")).get_decimal_string(2);
        auto xy = m.eval(c.real_const("X_y")).get_decimal_string(2);
        return std::format("{},{}", xx, xy);
    }
    return "NOT FOUND";
}
AOC_MAIN(part1, part2)
