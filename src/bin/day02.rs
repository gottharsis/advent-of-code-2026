use advent_of_code_2026::counter::CountExt;
use itertools::Itertools;

advent_of_code_2026::aoc_main!();

const COLORS: &str = "roygbv";

fn char_to_idx(c: char) -> usize {
    COLORS
        .find(c)
        .unwrap_or_else(|| panic!("Invalid char {c:?}"))
}

/// Steps forward around the 6-color wheel from `a` to `b` (a full lap if equal).
fn rainbow_distance(a: usize, b: usize) -> usize {
    (b + 5 - a) % 6 + 1
}

fn part1(input: &str) -> usize {
    std::iter::once('r')
        .chain(input.trim().chars())
        .map(char_to_idx)
        .tuple_windows()
        .map(|(prev, curr)| rainbow_distance(prev, curr))
        .sum()
}

fn part2(input: &str) -> usize {
    let counts = std::iter::once('r').chain(input.trim().chars()).counts();
    let mut current = 'r';
    let mut total_dist = 0;
    let mut visited = [false; 6];

    for _ in 0..6 {
        let cnt = counts.count(&current);
        if cnt == 0 {
            break;
        }
        total_dist += (cnt - 1) * 6; // repeated letters

        let n = char_to_idx(current);
        visited[n] = true;
        let Some((next, next_dist)) = COLORS
            .chars()
            .filter(|ch| !visited[char_to_idx(*ch)] && counts.count(ch) > 0)
            .map(|ch| (ch, rainbow_distance(n, char_to_idx(ch))))
            .max_by_key(|&(_, dist)| dist)
        else {
            break;
        };
        total_dist += next_dist;
        current = next;
    }

    total_dist
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code_2026::test_cases;

    #[test]
    fn test_dist() {
        assert_eq!(rainbow_distance(4, 2), 4);
    }

    test_cases!(test_part1, part1,
        "obbvb" => 16,
        "roygbv" => 11,
        "vbgyor" => 30,
        "vvvvvv" => 35,
    );

    test_cases!(test_part2, part2,
        "rrbbyy" => 32,
        "rybryb" => 32,
        "vrvbvg" => 33,
        "groovyyoyo" => 55,
        "roygbvroygbvroygbv" => 103,
    );
}
