#!/usr/bin/env bash
set -euo pipefail

if [[ ! ${1:-} =~ ^[0-9]+$ ]]; then
  echo "Usage: ./scripts/new_day.sh <day_number>" >&2
  exit 1
fi

cd "$(dirname "$0")/.."

YEAR=2026
DAY_NUM=$((10#$1))   # base 10, so 08 and 09 work
DAY=$(printf "day%02d" "$DAY_NUM")
SRC_PATH="src/days/${DAY}.cpp"
INPUT_PATH="inputs/${DAY}.txt"

mkdir -p inputs src/days

# Create the day's source if it doesn't exist yet
if [ ! -f "$SRC_PATH" ]; then
  cat << 'EOF' > "$SRC_PATH"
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
  echo "Created $SRC_PATH"
else
  echo "$SRC_PATH already exists, skipping."
fi

# Download input only if it doesn't exist yet (or is empty)
if [ ! -s "$INPUT_PATH" ]; then
  if [ -f .session ]; then
    SESSION=$(tr -d '[:space:]' < .session)
    echo "Downloading input for day $DAY_NUM..."
    if ! wget -q \
      --header="Cookie: session=$SESSION" \
      --user-agent="aoc new_day.sh (contact: you@example.com)" \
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
