#[macro_export]
macro_rules! aoc_main {
    () => {
        fn main() {
            let input = include_str!(concat!(
                env!("CARGO_MANIFEST_DIR"),
                "/inputs/",
                env!("CARGO_BIN_NAME"),
                ".txt"
            ));

            let start = std::time::Instant::now();
            let p1 = part1(input);
            println!("Part 1: {} ({:?})", p1, start.elapsed());

            let start = std::time::Instant::now();
            let p2 = part2(input);
            println!("Part 2: {} ({:?})", p2, start.elapsed());
        }
    };
}

#[macro_export]
macro_rules! aoc_test {
    // Same example for both parts
    ($example:expr => $p1:expr, $p2:expr) => {
        #[cfg(test)]
        mod tests {
            use super::*;

            #[test]
            fn test_part1() {
                assert_eq!(part1($example), $p1);
            }

            #[test]
            fn test_part2() {
                assert_eq!(part2($example), $p2);
            }
        }
    };

    // Separate examples for part 1 and part 2
    ($example1:expr => $p1:expr; $example2:expr => $p2:expr) => {
        #[cfg(test)]
        mod tests {
            use super::*;

            #[test]
            fn test_part1() {
                assert_eq!(part1($example1), $p1);
            }

            #[test]
            fn test_part2() {
                assert_eq!(part2($example2), $p2);
            }
        }
    };
}
