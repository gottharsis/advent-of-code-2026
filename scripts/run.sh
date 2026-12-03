#! /usr/bin/env bash

usage() {
    cat >&2 <<- EOF 
	Usage: $(basename "$0") <day>
	EOF
}

bin=$(printf 'day%02d' $1)
exec cargo run --bin "$bin"


