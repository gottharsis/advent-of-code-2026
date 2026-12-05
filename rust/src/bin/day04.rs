use advent_of_code_2026::test_log;
use itertools::{Itertools, enumerate};

advent_of_code_2026::aoc_main!();

fn find_pattern(barcode: &str, size: usize) -> Option<Vec<char>> {
    let mut pattern = vec!['?'; size];

    for (i, ch) in enumerate(barcode.chars()) {
        let j = i % size;
        if pattern[j] == ch || ch == '?' {
            continue;
        }
        if pattern[j] == '?' {
            pattern[j] = ch;
            continue;
        }

        return None;
    }

    Some(pattern)
}

fn cost(barcode: &str) -> usize {
    for size in 1..=barcode.len() {
        if let Some(pattern) = find_pattern(barcode, size) {
            test_log!(
                "For input {barcode} found pattern {}",
                pattern.into_iter().collect::<String>()
            );
            return size;
        }
    }
    unreachable!()
}

fn part1(input: &str) -> usize {
    input.lines().map(cost).sum()
}

fn part2(input: &str) -> usize {
    let combined = input.lines().join("");
    cost(&combined)
}

#[cfg(test)]
mod tests {
    use super::*;
    use rstest::rstest;

    #[rstest]
    #[case("rgbrgbrgb", 3)]
    #[case("?rv", 2)]
    #[case("o??v???y", 5)]
    #[case("??bg?v??", 4)]
    #[case("??b?????", 1)]
    fn test_cost(#[case] barcode: &str, #[case] expected: usize) {
        assert_eq!(cost(barcode), expected);
    }
}
