#!/usr/bin/env bash
set -euo pipefail

usage() {
  cat <<EOF
Usage: $(basename "$0") <day>

Set up a new day: download inputs/dayNN.txt (using the cookie in .session)
and create the Rust and C++ templates. Existing files are left alone.

Options:
  -h, --help  show this help
EOF
}

[[ ${1:-} == -h || ${1:-} == --help ]] && { usage; exit 0; }
[[ ${1:-} =~ ^[0-9]+$ ]] || { usage >&2; exit 1; }

cd "$(dirname "$0")/.."

YEAR=2026
DAY_NUM=$((10#$1)) # base 10, so 08 and 09 work
DAY=$(printf "day%02d" "$DAY_NUM")
RS_PATH="rust/src/bin/${DAY}.rs"
CPP_PATH="cpp/src/days/${DAY}.cpp"
INPUT_PATH="inputs/${DAY}.txt"

mkdir -p inputs rust/src/bin cpp/src/days

# Download input only if it doesn't exist yet (or is empty)
if [ ! -s "$INPUT_PATH" ]; then
  if [ -f .session ]; then
    SESSION=$(tr -d '[:space:]' < .session)
    echo "Downloading input for day $DAY_NUM..."
    if ! wget -q \
      --header="Cookie: session=$SESSION" \
      --user-agent="aoc start_day.sh (contact: you@example.com)" \
      "https://adventofcode.com/$YEAR/day/$DAY_NUM/input" \
      -O "$INPUT_PATH"; then
      rm -f "$INPUT_PATH"
      echo "Download failed (is the day unlocked and .session current?)" >&2
      exit 1
    fi
  else
    echo "No .session file found; creating empty $INPUT_PATH"
    touch "$INPUT_PATH"
  fi
fi

# create_if_missing <path>, template on stdin
create_if_missing() {
  if [ -f "$1" ]; then
    echo "$1 already exists, skipping."
  else
    cat > "$1"
    echo "Created $1"
  fi
}

create_if_missing "$RS_PATH" << 'EOF'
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

create_if_missing "$CPP_PATH" << 'EOF'
#include "lib/main.hpp"

int part1(std::string_view) { return 0; }
int part2(std::string_view) { return 0; }

constexpr std::string_view example = R"()";

TEST_CASE("part 1") {
    CHECK(part1(example) == 0);
}

TEST_CASE("part 2") {
    CHECK(part2(example) == 0);
}

AOC_MAIN(part1, part2)
EOF
