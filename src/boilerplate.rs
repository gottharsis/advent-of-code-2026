use std::fmt::{Debug, Display};

pub trait Answer {
    fn show(&self) -> String;
}

impl<T: Display, E: Debug> Answer for Result<T, E> {
    fn show(&self) -> String {
        match self {
            Ok(v) => v.to_string(),
            Err(e) => format!("ERROR: {e:?}"),
        }
    }
}

macro_rules! impl_answer {
    ($($t:ty),* $(,)?) => {
        $(impl Answer for $t {
            fn show(&self) -> String { self.to_string() }
        })*
    };
}
impl_answer!(
    u8, u16, u32, u64, u128, usize, i8, i16, i32, i64, i128, isize, String, &str
);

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
            println!(
                "Part 1: {} ({:?})",
                $crate::Answer::show(&p1),
                start.elapsed()
            );

            let start = std::time::Instant::now();
            let p2 = part2(input);
            println!(
                "Part 2: {} ({:?})",
                $crate::Answer::show(&p2),
                start.elapsed()
            );
        }
    };
}

#[track_caller]
pub fn check<T: PartialEq + Debug>(f: impl Fn(&str) -> T, cases: &[(&str, T)]) {
    for (input, expected) in cases {
        let actual = f(input);
        assert_eq!(
            actual, *expected,
            "input: {input:?}, expected: {expected:?}, actual: {actual:?}"
        );
    }
}
