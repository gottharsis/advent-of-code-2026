#!/usr/bin/env bash
set -euo pipefail
usage() {
  cat <<EOF
Usage: $(basename "$0") [-p] <day> [rust|cpp]

Run a day's solution in Rust, C++, or both (the default).

Options:
  -p          optimized prod build (rust --release, cpp make prod)
  -h, --help  show this help
EOF
}

[[ ${1:-} == -h || ${1:-} == --help ]] && { usage; exit 0; }

prod=0
[[ ${1:-} == -p ]] && { prod=1; shift; }
[[ -n ${1:-} ]] || { usage >&2; exit 1; }
day=$(printf 'day%02d' "$((10#$1))")
cd "$(dirname "$0")/.."

if ((prod)); then cargo_args=(--release) make_target=prod; else cargo_args=() make_target=run; fi

case "${2:-both}" in
  rust | both) echo "== rust =="; cargo run -q "${cargo_args[@]}" --bin "$day" ;;&
  cpp | both) echo "== cpp =="; make -sC cpp "$make_target" DAY="${day#day}" ;;
esac
