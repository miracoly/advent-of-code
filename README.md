# Advent of Code

My solutions to [Advent of Code](https://adventofcode.com), one folder per year.
I use the puzzles to learn C++.

## A note on AI

I solve the puzzles myself. I use AI only for the scaffolding around them:
build setup, tooling and test cases taken from the puzzle examples. AI
does not write the solutions.

## 2026

C++23 with CMake, GoogleTest and [Task](https://taskfile.dev).

```sh
nix develop          # or: direnv allow
cd 2026
task new DAY=4       # scaffold day04 from template/
task test DAY=4      # run the tests of a day
task run DAY=4       # run a day on its input.txt (stdin)
task --list          # all tasks
```

Puzzle inputs go into `dayNN/input.txt` and are not committed.
