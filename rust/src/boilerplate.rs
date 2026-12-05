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

pub fn run<T: Answer>(part: u8, f: impl Fn(&str) -> T, input: &str) {
    let start = std::time::Instant::now();
    let ans = f(input);
    println!("Part {part}: {} ({:?})", ans.show(), start.elapsed());
}

#[macro_export]
macro_rules! aoc_main {
    () => {
        fn main() {
            let input = include_str!(concat!(
                env!("CARGO_MANIFEST_DIR"),
                "/../inputs/",
                env!("CARGO_BIN_NAME"),
                ".txt"
            ));
            $crate::run(1, part1, input);
            $crate::run(2, part2, input);
        }
    };
}

pub fn format_input(input: &str) -> String {
    if !input.contains('\n') {
        input.to_owned()
    } else {
        let indented: String = input
            .split_inclusive('\n')
            .map(|line| format!("\t{line}"))
            .collect();
        format!("\n{indented}")
    }
}

/// `test_cases!(name, func, "input" => expected, ...);` -- inputs are passed through `indoc!`.
#[macro_export]
macro_rules! test_cases {
    ($test:ident, $func:ident, $($input:literal => $expected:expr),+ $(,)?) => {
        #[rstest::rstest]
        $(#[case(indoc::indoc!($input), $expected)])+
        fn $test<E: std::fmt::Display>(#[case] input: &str, #[case] expected: E) {
            assert_eq!($func(input).to_string(), expected.to_string(), "for input: {}", $crate::format_input(input));
        }
    };
}

#[macro_export]
macro_rules! test_log {
    ($($arg:tt)*) => {
        if cfg!(test) {
            println!($($arg)*);
        }
    };
}
