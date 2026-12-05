#!/usr/bin/env bash
set -euo pipefail
day=$(printf 'day%02d' "$((10#${1:?usage: $(basename "$0") <day> [rust|cpp]}))")
cd "$(dirname "$0")/.."

case "${2:-both}" in
  rust | both) echo "== rust =="; cargo run -q --bin "$day" ;;&
  cpp | both) echo "== cpp =="; make -sC cpp run DAY="${day#day}" ;;
esac
