#!/usr/bin/env bash
exec cargo run --bin "$(printf 'day%02d' "${1:?usage: $(basename "$0") <day>}")"
