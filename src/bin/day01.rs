use std::collections::HashMap;

use itertools::Itertools;

advent_of_code_2026::aoc_main!();

fn counts(input: &str) -> HashMap<u64, usize> {
    input
        .lines()
        .map(|line| line.parse::<u64>().unwrap())
        .counts()
}

/// Product of the 3 most common numbers.
fn part1(input: &str) -> u64 {
    counts(input)
        .into_iter()
        .k_largest_by_key(3, |&(n, cnt)| (cnt, n))
        .map(|(n, _)| n)
        .product()
}

/// Product of the 3 least common numbers.
fn part2(input: &str) -> u64 {
    counts(input)
        .into_iter()
        .k_smallest_by_key(3, |&(n, cnt)| (cnt, n))
        .map(|(n, _)| n)
        .product()
}

#[cfg(test)]
mod tests {
    use super::*;
    const EXAMPLE: &str = "\
57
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
76";

    #[test]
    fn test_part1() {
        assert_eq!(part1(EXAMPLE), 186276);
    }

    #[test]
    fn test_part2() {
        assert_eq!(part2(EXAMPLE), 193050);
    }
}
