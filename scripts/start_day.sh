#!/usr/bin/env bash
set -euo pipefail

DAY_NUM="${1:?usage: $(basename "$0") <day>}"
DAY=$(printf "day%02d" "$DAY_NUM")
BIN_PATH="src/bin/${DAY}.rs"
INPUT_PATH="inputs/${DAY}.txt"

mkdir -p inputs src/bin

# Download input only if it doesn't exist yet (or is empty)
if [ ! -s "$INPUT_PATH" ]; then
  if [ -f .session ]; then
    SESSION=$(tr -d '[:space:]' < .session)
    echo "Downloading input for Day $DAY_NUM..."

    wget -q \
      --header="Cookie: session=$SESSION" \
      "https://adventofcode.com/2026/day/$DAY_NUM/input" \
      -O "$INPUT_PATH"
  else
    echo "No .session file found; creating empty $INPUT_PATH"
    touch "$INPUT_PATH"
  fi
fi

# Create day binary if it doesn't exist yet
if [ ! -f "$BIN_PATH" ]; then
  cat << 'EOF' > "$BIN_PATH"
advent_of_code_2026::aoc_main!();

fn part1(_input: &str) -> usize {
    0
}

fn part2(_input: &str) -> usize {
    0
}

#[cfg(test)]
mod tests {
    use super::*;
    use advent_of_code_2026::test_cases;

    test_cases!(test_part1, part1, "" => 0);
    test_cases!(test_part2, part2, "" => 0);
}
EOF
  echo "Created $BIN_PATH"
else
  echo "$BIN_PATH already exists, skipping."
fi

