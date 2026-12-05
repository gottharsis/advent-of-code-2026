# advent-of-code-2026

Solutions to Advent of Code 2026, in Rust (`rust/`) and C++ (`cpp/`).

Both read their puzzle input from the shared `inputs/dayNN.txt`. The Rust side uses `include_str!`, so that file must exist for it to compile.

```sh
./scripts/start_day.sh 5     # download input, create rust + cpp templates
./scripts/run.sh 5           # run both (or: ./scripts/run.sh 5 rust|cpp)
./scripts/run.sh -p 5        # same, optimized (rust --release, cpp make prod)
./scripts/run.sh -p all      # every day (also takes rust|cpp)

cargo test                   # rust tests (works from the repo root)
make -C cpp test             # cpp tests; see cpp/Makefile for RELEASE=1 / NOTEST=1 / run-all
```

Put your adventofcode.com session cookie in `.session` (gitignored) to download inputs automatically.
