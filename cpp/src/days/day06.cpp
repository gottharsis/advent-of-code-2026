#include <format>
#include <queue>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

#include "lib/common.hpp"
#include "lib/main.hpp"

using adjlist = std::unordered_map<int, std::vector<int>>;
using intset = std::unordered_set<int>;

void process_line(std::string_view line, adjlist& adj) {
    auto pos = line.find('-');
    if (pos == std::string_view::npos) {
        throw std::runtime_error{"Line did not contain '-'"};
    }

    auto u = aoc::parse_int(line.substr(0, pos));

    const auto rhs = aoc::sv_split_map(line.substr(pos + 1), ',', aoc::parse_int);

    for (int v : rhs) {
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
}

auto edges(const adjlist& adj) {
    intset e;
    for (auto& [key, value] : adj) {
        if (value.size() != 4) {
            e.insert(key);
        }
    }
    return e;
}

auto neighbor_set(const adjlist& adj, const intset& seen, const std::ranges::range auto& nodes)
    -> intset {
    return nodes | std::views::transform([&adj](auto n) -> const auto& { return adj.at(n); })
           | std::views::join | std::views::filter([&seen](auto n) { return !seen.contains(n); })
           | std::ranges::to<intset>();
}

auto build_graph(std::string_view input) {
    adjlist adj;
    for (auto line : aoc::sv_split(aoc::trim(input), '\n')) {
        process_line(line, adj);
    }
    return adj;
}

int part1(std::string_view input) {
    auto adj = build_graph(input);

    std::unordered_map<int, int> degree;
    for (const auto& [k, v] : adj) {
        degree[k] = v.size();
    }

    intset seen;
    auto candidates = degree | std::views::filter([](auto& item) { return item.second != 4; })
                      | std::views::transform([](auto const& item) { return item.first; })
                      | std::ranges::to<intset>();

    while (candidates.size() > 1) {
        seen.insert_range(candidates);
        auto neighbors = neighbor_set(adj, seen, candidates);
        candidates = neighbors;
    }

    return *std::ranges::begin(candidates);
}

auto bfs(const adjlist& adj, int start) {
    std::unordered_map<int, int> d;
    d[start] = 0;
    std::queue<std::pair<int, int>> q;
    q.emplace(start, 0);

    while (!q.empty()) {
        const auto [u, du] = q.front();
        q.pop();

        for (const auto v : adj.at(u)) {
            if (d.contains(v)) {
                continue;
            }
            d[v] = du + 1;
            q.emplace(v, du + 1);
        }
    }
    return d;
}

auto assign_coordinates(const adjlist& adj) {
    int N = static_cast<int>(sqrt(adj.size()));  // square size

    auto two_corners = adj | std::views::filter([](const auto& entry) {
                           return entry.second.size() == 2;
                       })
                       | std::views::transform([](const auto& entry) { return entry.first; })
                       | std::views::take(2) | std::ranges::to<std::vector>();

    auto c1 = two_corners[0];
    auto c2 = two_corners[1];

    std::unordered_map<int, std::pair<int, int>> coords;
    coords[c1] = {0, 0};
    coords[c2] = {N, 0};

    auto d1 = bfs(adj, c1);
    auto d2 = bfs(adj, c2);

    // now we have the system of equations:
    // d1[u] = x + y
    // d2[u] = (N - x) + y
    // which has the solution:
    // y = (d1[u] + d2[u] - N) / 2
    // x = d1[u] - y

    for (const auto& entry : adj) {
        const auto u = entry.first;
        if (u == c1 || u == c2) {
            continue;
        }
        const auto a = d1[u], b = d2[u];
        const int y = (a + b - N) / 2;
        const int x = (a - y);
        coords[u] = {x, y};
    }

    return coords;
}

using matrix_33 = std::array<std::array<double, 3>, 3>;
//** Hardcoded 3x3 inverse by cramer's rule
auto invert_33(const matrix_33 m) {
    double c00 = (m[1][1] * m[2][2] - m[1][2] * m[2][1]);
    double c01 = -(m[1][0] * m[2][2] - m[1][2] * m[2][0]);
    double c02 = (m[1][0] * m[2][1] - m[1][1] * m[2][0]);

    double c10 = -(m[0][1] * m[2][2] - m[0][2] * m[2][1]);
    double c11 = (m[0][0] * m[2][2] - m[0][2] * m[2][0]);
    double c12 = -(m[0][0] * m[2][1] - m[0][1] * m[2][0]);

    double c20 = (m[0][1] * m[1][2] - m[0][2] * m[1][1]);
    double c21 = -(m[0][0] * m[1][2] - m[0][2] * m[1][0]);
    double c22 = (m[0][0] * m[1][1] - m[0][1] * m[1][0]);

    // 2. Compute determinant using the first row and its cofactors
    double det = m[0][0] * c00 + m[0][1] * c01 + m[0][2] * c02;

    // Check if matrix is invertible (singular check)
    if (std::abs(det) < 1e-9) {
        throw std::runtime_error("Not invertible");
    }

    // 3. Transpose cofactors (adjugate) and multiply by 1/det
    matrix_33 inv;
    double invDet = 1.0 / det;
    inv[0][0] = c00 * invDet;
    inv[0][1] = c10 * invDet;
    inv[0][2] = c20 * invDet;
    inv[1][0] = c01 * invDet;
    inv[1][1] = c11 * invDet;
    inv[1][2] = c21 * invDet;
    inv[2][0] = c02 * invDet;
    inv[2][1] = c12 * invDet;
    inv[2][2] = c22 * invDet;

    return inv;
}

auto multiply_33(const matrix_33 A, const matrix_33 B) {
    matrix_33 result{};
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            for (int k = 0; k < 3; k++) {
                result[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return result;
}

auto matrix_vector_3(const matrix_33 A, const std::array<double, 3> V) {
    std::array<double, 3> result{};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            result[i] += A[i][j] * V[j];
        }
    }
    return result;
}
std::string part2(std::string_view input) {
    const auto graph = build_graph(input);
    const auto assigned_coords = assign_coordinates(graph);

    const auto a = assigned_coords.at(1), b = assigned_coords.at(2), c = assigned_coords.at(3);

    const matrix_33 initial = {
        {{static_cast<double>(a.first), static_cast<double>(b.first), static_cast<double>(c.first)},
         {static_cast<double>(a.second), static_cast<double>(b.second),
          static_cast<double>(c.second)},
         {1, 1, 1}}
    };

    const matrix_33 final = {{{47, 29, 56}, {30, 59, 35}, {1, 1, 1}}};

    const matrix_33 transform = multiply_33(final, invert_33(initial));

    const auto q = assigned_coords.at(2026);
    const std::array<double, 3> vec = {
        static_cast<double>(q.first), static_cast<double>(q.second), 1.0
    };
    const auto image = matrix_vector_3(transform, vec);
    return std::format("{},{}", static_cast<int>(image[0]), static_cast<int>(image[1]));
}

AOC_MAIN(part1, part2)
