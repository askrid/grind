# grind

LeetCode practice in C++.

## Commands

```sh
./planner.py                        # today's problems
./planner.py 1201                   # record it as solved
./planner.py 1201 2 "off by one"    # with a grade and a note
```

Grades: 1 failed, 2 needed help, 3 solved, 4 easy.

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
