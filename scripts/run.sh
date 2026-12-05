#!/usr/bin/env bash
set -euo pipefail
usage() {
  cat <<EOF
Usage: $(basename "$0") [-p] <day|all> [rust|cpp]

Run a day's solution (or every day's, with "all") in Rust, C++, or both (the default).

Options:
  -p          optimized prod build (rust --release, cpp make prod)
  -h, --help  show this help
EOF
}

[[ ${1:-} == -h || ${1:-} == --help ]] && { usage; exit 0; }

prod=0
[[ ${1:-} == -p ]] && { prod=1; shift; }
[[ ${1:-} =~ ^([0-9]+|all)$ ]] || { usage >&2; exit 1; }
lang=${2:-both}
[[ $lang =~ ^(rust|cpp|both)$ ]] || { usage >&2; exit 1; }
cd "$(dirname "$0")/.."

if ((prod)); then cargo_args=(--release) make_target=prod; else cargo_args=() make_target=run; fi

# run_day dayNN: run it in each selected language that has a solution file
run_day() {
  if [[ $lang != cpp ]]; then
    echo "== rust =="
    if [[ -f rust/src/bin/$1.rs ]]; then cargo run -q "${cargo_args[@]}" --bin "$1"; else echo "(no solution)"; fi
  fi
  if [[ $lang != rust ]]; then
    echo "== cpp =="
    if [[ -f cpp/src/days/$1.cpp ]]; then
      make -sC cpp "$make_target" DAY="${1#day}" | { grep -v '^ninja: no work to do\.$' || true; }
    else
      echo "(no solution)"
    fi
  fi
}

if [[ $1 == all ]]; then
  for day in $(ls rust/src/bin/ cpp/src/days/ | sed -n 's/^\(day[0-9][0-9]\)\..*/\1/p' | sort -u); do
    echo "########## $day"
    run_day "$day"
  done
else
  run_day "$(printf 'day%02d' "$((10#$1))")"
fi
