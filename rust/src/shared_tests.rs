use std::fmt::Display;

pub struct TestCase {
    pub input: String,
    pub output: String,
}

/// Parses a shared test file: each case is its input lines followed by an `= answer` line, and a
/// `---` line separates part 1 cases from part 2 cases. Inputs are trimmed, matching `aoc_main!`.
pub fn parse_test_cases(input: &str) -> Result<(Vec<TestCase>, Vec<TestCase>), String> {
    let mut cases_part1 = Vec::new();
    let mut cases_part2 = Vec::new();
    let mut is_part1 = true;

    let mut cases = &mut cases_part1;

    let mut input_buf = String::new();
    for line in input.lines() {
        let line = line.trim_end();
        // allow blank lines between cases
        if input_buf.is_empty() && line.is_empty() {
            continue;
        } else if line.starts_with("---") {
            if input_buf.is_empty() && is_part1 {
                is_part1 = false;
                cases = &mut cases_part2;
            } else {
                return Err("Malformed input near '---'".to_string());
            }
        } else if let Some(answer) = line.strip_prefix('=') {
            let answer = answer.trim();
            if answer.is_empty() {
                return Err(format!("Missing answer: '{line}'"));
            }
            let case_input = std::mem::take(&mut input_buf);
            cases.push(TestCase {
                input: case_input.trim().to_string(),
                output: answer.to_string(),
            });
        } else {
            if !input_buf.is_empty() {
                input_buf.push('\n');
            }
            input_buf.push_str(line);
        }
    }

    if !input_buf.trim().is_empty() {
        return Err(format!("Input has no answer line:\n{}", input_buf.trim()));
    }

    Ok((cases_part1, cases_part2))
}

/// Runs `f` on every case, returning a description of each failure.
pub fn check_cases<T: Display>(
    part: &str,
    f: impl Fn(&str) -> T,
    cases: &[TestCase],
) -> Vec<String> {
    cases
        .iter()
        .filter_map(|tc| {
            let actual = f(&tc.input).to_string();
            (actual != tc.output).then(|| {
                format!(
                    "{part}: expected {}, got {actual}, for input: {}",
                    tc.output,
                    crate::format_input(&tc.input)
                )
            })
        })
        .collect()
}

#[macro_export]
macro_rules! shared_test_cases {
    () => {
        #[cfg(test)]
        mod shared {
            use super::*;
            #[test]
            fn cases() {
                let path = concat!(
                    env!("CARGO_MANIFEST_DIR"),
                    "/../tests/",
                    env!("CARGO_BIN_NAME"),
                    ".txt"
                );
                let input = match std::fs::read_to_string(path) {
                    Ok(input) => input,
                    Err(e) if e.kind() == std::io::ErrorKind::NotFound => {
                        println!("no shared test file at {path}; skipping");
                        return;
                    }
                    Err(e) => panic!("couldn't read {path}: {e}"),
                };

                let (part1_cases, part2_cases) = $crate::shared_tests::parse_test_cases(&input)
                    .unwrap_or_else(|e| panic!("couldn't parse {path}: {e}"));

                let mut failures = $crate::shared_tests::check_cases("part1", part1, &part1_cases);
                failures.extend($crate::shared_tests::check_cases("part2", part2, &part2_cases));

                assert!(
                    failures.is_empty(),
                    "{} of {} shared cases failed:\n{}",
                    failures.len(),
                    part1_cases.len() + part2_cases.len(),
                    failures.join("\n")
                );
            }
        }
    };
}
