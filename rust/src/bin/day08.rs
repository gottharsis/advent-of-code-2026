advent_of_code_2026::aoc_main!();
use std::collections::VecDeque;

use itertools::Itertools;

fn simulate_naive(seed: &str, total_length: usize) -> String {
    let mut result: Vec<char> = Vec::with_capacity(total_length * 2);

    result.extend(seed.chars());

    let mut step = 1;
    while result.len() < total_length {
        let rng = ((step - 1)..(step - 1 + step)).rev();
        for i in rng {
            if result.len() == total_length {
                break;
            }
            result.push(result[i]);
        }
        step += 1;
    }

    String::from_iter(result)
}

fn parse_input(input: &str) -> (&str, usize, usize) {
    let (l1, l2, l3) = input.trim().lines().collect_tuple().expect("Invalid input");
    let (_, seed) = l1.split_once(' ').expect("Invalid input for seed");
    let start = l2
        .split(' ')
        .next_back()
        .and_then(|s| s.parse::<usize>().ok())
        .expect("Invalid input for start");

    let length = l3
        .split(' ')
        .next_back()
        .and_then(|s| s.parse::<usize>().ok())
        .expect("Invalid input for length");
    (seed, start, length)
}

fn part1(_input: &str) -> String {
    let (seed, start, length) = parse_input(_input);
    let buf = simulate_naive(seed, start + length);
    buf[start - 1..start + length - 1].to_string()
}

// We can express the following recursion: (semi open intervals everywhere)
// Step 0: P[0..L] = seed
// Step n (for n >= 1):
//     let m = n(n-1)/2 + L
//     this step copies P[n-1..2n-1].rev() to P[m..m+n]
//
// Inverting this:
// To find P[k]: express k = n(n-1)/2 + L + i --> k was the ith character written in step n (0-indexed)
// Then, let j = [n-1..2n-1].rev().nth(i) == 2n-2-i
// Then, P[k] = P[j]
//
//
// Now, a closed form for recovering n from k--
// We have n(n-1) / 2 <= k - L < n(n+1) / 2
// ==> 4n(n-1) <= 8(k-L) < 4n(n+1)
// ==> (2n-1)^2 <= 8(k-L) + 1 < (2n+1)^2
// ==> (2n-1) <= sqrt(8(k-L) + 1) < 2n + 1
// ==> isqrt(8(k-L)+1) is either 2n-1 or 2n.
// ==> (isqrt(8(k-L)+1)+1) // 2 is either (2n) // 2 = n or (2n+1) //2 = n.
fn find_char(seed: &str, k: usize) -> char {
    let l = seed.len();
    if k < l {
        return seed.chars().nth(k).unwrap();
    }
    let n = ((8 * k.checked_sub(l).unwrap()) + 1).isqrt().div_ceil(2);
    let i = k.checked_sub((n * (n - 1)) / 2 + l).unwrap();

    find_char(seed, (2 * n - 2).checked_sub(i).unwrap())
}

fn part2(_input: &str) -> String {
    let (seed, start, length) = parse_input(_input);
    let start = start + 100_000_000_000_000;

    ((start - 1)..(start + length - 1))
        .map(|k| find_char(seed, k))
        .collect::<String>()
}
