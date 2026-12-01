use std::cmp::Reverse;
use std::collections::{BinaryHeap, HashMap};

advent_of_code_2026::aoc_main!();

fn part1(input: &str) -> u64 {
    const N: usize = 3;
    let counts = input.lines().map(|line| line.parse::<u64>().unwrap()).fold(
        HashMap::new(),
        |mut acc, n| {
            *acc.entry(n).or_insert(0) += 1;
            acc
        },
    );

    let mut heap = BinaryHeap::with_capacity(N + 1);
    for (item, count) in counts {
        heap.push(Reverse((count, item)));
        if heap.len() > N {
            heap.pop();
        }
    }

    let heap = heap.into_sorted_vec();
    if cfg!(test) {
        println!("{:?}", heap);
    }
    heap.into_iter()
        .map(|Reverse((_count, item))| item)
        .product()
}

fn part2(input: &str) -> u64 {
    const N: usize = 3;
    let counts = input.lines().map(|line| line.parse::<u64>().unwrap()).fold(
        HashMap::new(),
        |mut acc, n| {
            *acc.entry(n).or_insert(0) += 1;
            acc
        },
    );

    let mut heap = BinaryHeap::with_capacity(N + 1);
    for (item, count) in counts {
        heap.push((count, item));
        if heap.len() > N {
            heap.pop();
        }
    }

    let heap = heap.into_sorted_vec();
    heap.into_iter().map(|(_count, item)| item).product()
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
