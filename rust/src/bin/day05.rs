advent_of_code_2026::aoc_main!();

use std::collections::HashSet;

type ButtonFn = Box<dyn Fn(u64) -> u64>;

fn octal(n: u64) -> u64 {
    format!("{:o}", n).parse::<u64>().unwrap()
}

fn parse_button(text: &str) -> ButtonFn {
    match text {
        "bksp" => Box::new(|n| n / 10),
        "oct" => Box::new(octal),
        t if t.contains("->") => {
            let (a, b) = t.split_once("->").unwrap();
            let (a, b) = (a.to_owned(), b.to_owned());
            Box::new(move |n| {
                n.to_string()
                    .replace(&a, &b)
                    .parse::<u64>()
                    .expect("Replacement did not parse")
            })
        }
        t if t.starts_with("/") => {
            let denominator = t[1..].parse::<u64>().expect("error while parsing /");
            Box::new(move |n| n / denominator)
        }
        t if t.starts_with("*") => {
            let factor = t[1..].parse::<u64>().expect("error while parsing *");
            Box::new(move |n| n * factor)
        }
        t if let Ok(a) = t.parse::<u64>() => Box::new(move |n| 10 * n + a),
        _ => panic!("Invalid button text"), // probably should be a result but this is a very
                                            // controlled environment
    }
}

fn part1(input: &str) -> u64 {
    let buttons = input
        .split(" ")
        .map(|a| a.trim_matches(['[', ']']))
        .map(parse_button)
        .collect::<Vec<_>>();

    itertools::iproduct!(buttons.iter(), buttons.iter(), buttons.iter())
        .map(|(b1, b2, b3)| b3(b2(b1(0))))
        .collect::<HashSet<u64>>()
        .into_iter()
        .sum()
}

fn part2(input: &str) -> u64 {
    let buttons = input
        .split(" ")
        .map(|a| a.trim_matches(['[', ']']))
        .map(parse_button)
        .collect::<Vec<_>>();

    let mut seen: HashSet<u64> = HashSet::new();

    fn dfs(curr: u64, seen: &mut HashSet<u64>, buttons: &[ButtonFn]) {
        if seen.contains(&curr) {
            return;
        }
        seen.insert(curr);
        for button in buttons.iter() {
            let next = button(curr);
            // failsafe: numbers can't get too large
            if next >= 10_000 {
                continue;
            }
            dfs(next, seen, buttons);
        }
    }

    dfs(0, &mut seen, &buttons);

    seen.into_iter().sum()
}

#[cfg(test)]
mod tests {
    use super::*;
    #[rstest::rstest]
    #[case("3", 0, 3)]
    #[case("3", 3, 33)]
    #[case("*11", 0, 0)]
    #[case("*11", 123, 1353)]
    #[case("/7", 118, 16)]
    #[case("/7", 16, 2)]
    #[case("1->8", 101, 808)]
    #[case("0->8", 0, 8)]
    #[case("oct", 123, 173)]
    #[case("oct", 173, 255)]
    #[case("bksp", 26, 2)]
    #[case("bksp", 2, 0)]
    fn test_parse(#[case] txt: &str, #[case] n: u64, #[case] output: u64) {
        let f = parse_button(txt);
        let result = f(n);
        assert_eq!(result, output);
    }
}
