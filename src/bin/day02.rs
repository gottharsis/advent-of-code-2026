advent_of_code_2026::aoc_main!();
use advent_of_code_2026::counter::Counter;
use itertools::Itertools;

fn char_to_idx(c: char) -> u32 {
    match c {
        'r' => 0,
        'o' => 1,
        'y' => 2,
        'g' => 3,
        'b' => 4,
        'v' => 5,
        _ => panic!("Invalid char {c:?}"),
    }
}

fn rainbow_distance(n1: impl Into<i64>, n2: impl Into<i64>) -> u32 {
    let d = (n2.into() - n1.into()).rem_euclid(6);
    (if d == 0 { 6 } else { d }).try_into().unwrap()
}

fn part1(input: &str) -> i64 {
    let chars: Vec<u32> = std::iter::once('r')
        .chain(input.trim().chars())
        .map(char_to_idx)
        .collect();

    chars
        .iter()
        .tuple_windows()
        .fold(0i64, |acc, (prev, curr)| {
            acc + (rainbow_distance(*prev, *curr) as i64)
        })
}

fn part2(input: &str) -> u32 {
    let counts = std::iter::once('r')
        .chain(input.trim().chars())
        .collect::<Counter<_>>();
    let mut current = 'r';
    let mut total_dist = 0;
    let mut visited = [false; 6];

    for _ in 0..6 {
        let cnt = counts.count(&current) as u32;
        if cnt == 0 {
            break;
        }
        total_dist += (cnt - 1) * 6; // repeated letters

        let n = char_to_idx(current);
        visited[n as usize] = true;
        let Some((next, _, next_dist)) = "roygbv"
            .chars()
            .map(|ch| {
                let n2 = char_to_idx(ch);
                (ch, char_to_idx(ch), rainbow_distance(n, n2))
            })
            .filter(|(ch, n, _dist)| !visited[*n as usize] && counts.count(ch) > 0)
            .max_by_key(|(_ch, _n2, dist)| *dist)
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
    use advent_of_code_2026::check;

    use super::*;
    #[test]
    fn test_dist() {
        assert_eq!(rainbow_distance(4, 2), 4);
    }

    #[test]
    fn test_part1() {
        check(
            part1,
            &[
                ("obbvb", 16),
                ("roygbv", 11),
                ("vbgyor", 30),
                ("vvvvvv", 35),
            ],
        );
    }

    #[test]
    fn test_part2() {
        check(
            part2,
            &[
                ("rrbbyy", 32),
                ("rybryb", 32),
                ("vrvbvg", 33),
                ("groovyyoyo", 55),
                ("roygbvroygbvroygbv", 103),
            ],
        );
    }
}
