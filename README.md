# grind

LeetCode practice in C++20.

- `solutions/` accepted solutions, `<id>.<slug>.cpp`
- `ref/` data structures and algorithms, see its [index](ref/README.md)
- `planner.py` picks the problems of the day
- `problems.tsv` what to practice, by topic, most important topics first
- `log.tsv` every attempt; to start your own, delete it

## Commands

```sh
./planner.py                        # today's problems
./planner.py 1201                   # record it as solved
./planner.py 1201 2 "off by one"    # with a grade and a note
```

Grades: 1 failed, 2 needed help, 3 solved, 4 easy.
Needs Python 3.12 or newer.

Do them in any order, and as many as you like. When all three are done, three
more appear. Missed days don't pile up. If you are stuck on a problem, read a
solution and record a 2, otherwise it stays on the list.

To fix a mistake or add a missed attempt, edit `log.tsv`. The columns are
separated by tabs, the order of the rows does not matter, and `-` stands for an
unknown grade.

## How problems are picked

Each day has two problems from topics that are due and one from a new topic. If
one kind runs out, the other fills up. The topic itself is not shown.

- The grade sets when a topic is due again: 1 after a day, 2 after two days, 3
  after 2.5 times the days since its last attempt, 4 after 4 times. A 3 or 4
  never shortens the wait, and 60 days is the most.
- The percentage is a rough estimate of how much is still remembered: 90% on
  the day a topic is due, lower after that. The lowest comes first.
- A failed problem comes back. Otherwise the next one is unseen, and once a
  topic has none left, the oldest.

## Working on this repository

- C++ flags are in `compile_flags.txt`. clangd reads it by itself, a compiler
  needs `c++ @compile_flags.txt file.cpp`.
- Commit scopes: `solutions`, `ref`, `planner`, `log`.
- When helping with practice: give hints before solutions, review the solution,
  then log the attempt and commit.
