#!/usr/bin/env python3
"""Show the problems of the day, or record an attempt. See README.md."""

import argparse
import sys
from collections import defaultdict
from collections.abc import Callable, Iterable, Iterator
from dataclasses import dataclass, field
from datetime import date
from enum import IntEnum
from itertools import batched, zip_longest
from operator import attrgetter
from pathlib import Path
from typing import NamedTuple, Self

ROOT = Path(__file__).resolve().parent
PROBLEMS = ROOT / "problems.tsv"
LOG = ROOT / "log.tsv"
LOG_HEADER = "date\tproblem\tgrade\tnote\n"

PER_DAY = 3
MAX_GAP = 60  # days
DUE = 0.9  # a topic is due when its retention has dropped to this


class Grade(IntEnum):
    FAILED = 1
    NEEDED_HELP = 2
    SOLVED = 3
    EASY = 4

    @property
    def label(self) -> str:
        return self.name.lower().replace("_", " ")


@dataclass(frozen=True)
class Problem:
    topic: str
    id: int
    difficulty: str
    title: str

    @classmethod
    def parse(cls, topic: str, problem: str, difficulty: str, title: str) -> Self:
        return cls(topic, int(problem), difficulty, title)


@dataclass(frozen=True)
class Attempt:
    day: date
    problem: int
    grade: Grade | None  # None if unknown

    @classmethod
    def parse(cls, day: str, problem: str, grade: str, *_note: str) -> Self:
        return cls(
            date.fromisoformat(day),
            int(problem),
            None if grade == "-" else Grade(int(grade)),
        )


@dataclass
class Topic:
    problems: list[Problem] = field(default_factory=list)
    attempts: list[Attempt] = field(default_factory=list)  # oldest first

    def retention(self, today: date) -> float | None:
        """Rough share that is still remembered, None if never graded."""
        gap, last = 1.0, None
        for attempt in self.attempts:
            if attempt.grade is not None:
                days = (attempt.day - last).days if last else 1
                gap, last = next_gap(gap, days, attempt.grade), attempt.day
        return DUE ** ((today - last).days / gap) if last else None

    def next_problem(self) -> Problem:
        """A failed one, else the first unseen one, else the oldest."""
        latest = {attempt.problem: attempt for attempt in self.attempts}

        def rank(problem: Problem) -> tuple[int, date]:
            attempt = latest.get(problem.id)
            if attempt is None:
                return 1, date.min
            return 0 if attempt.grade is Grade.FAILED else 2, attempt.day

        return min(self.problems, key=rank)


class Pick(NamedTuple):
    problem: Problem
    retention: float | None  # of its topic, None if that is new


def next_gap(gap: float, days: int, grade: Grade) -> float:
    """Days until a topic is due again, `days` after its last attempt."""
    match grade:
        case Grade.FAILED:
            return 1
        case Grade.NEEDED_HELP:
            return 2
        case Grade.SOLVED:
            return min(max(gap, days * 2.5), MAX_GAP)
        case Grade.EASY:
            return min(max(gap, days * 4), MAX_GAP)


def plan(
    problems: dict[int, Problem], log: Iterable[Attempt], today: date
) -> list[Pick]:
    """One problem for every topic, in the order to practice them."""
    topics: defaultdict[str, Topic] = defaultdict(Topic)
    for problem in problems.values():
        topics[problem.topic].problems.append(problem)
    for attempt in sorted(log, key=lambda attempt: attempt.day):
        if attempt.problem in problems:
            topics[problems[attempt.problem].topic].attempts.append(attempt)

    new: list[Pick] = []
    due: list[Pick] = []
    early: list[Pick] = []
    # Topics never tried come before those that were tried but not graded.
    for topic in sorted(topics.values(), key=lambda topic: bool(topic.attempts)):
        retention = topic.retention(today)
        pick = Pick(topic.next_problem(), retention)
        if retention is None:
            new.append(pick)
        elif retention <= DUE:
            due.append(pick)
        else:
            early.append(pick)
    due.sort(key=attrgetter("retention"))
    early.sort(key=attrgetter("retention"))

    # Mix one new topic into every PER_DAY. Every third day it comes first, so
    # that doing only the first problem of a day still reaches all topics.
    order: list[Pick] = []
    if today.toordinal() % 3 == 0:
        order, new = new[:1], new[1:]
    pairs = zip_longest(
        batched(due, max(PER_DAY - 1, 1)), batched(new, 1), fillvalue=()
    )
    for reviews, fresh in pairs:
        order += reviews + fresh
    return order + early


def read[Row](path: Path, parse: Callable[..., Row]) -> Iterator[Row]:
    """The rows of a table. A broken one is reported and left out."""
    with path.open(encoding="utf-8", errors="replace") as file:
        for number, line in enumerate(file, start=1):
            cells = [cell.strip() for cell in line.split("\t")]
            if not line.strip() or cells[0] in ("date", "topic"):
                continue  # blank, or the header
            try:
                yield parse(*cells)
            except (TypeError, ValueError):
                print(
                    f"{path.name}, line {number} is ignored, it needs valid "
                    f"values separated by tabs: {line.strip()}",
                    file=sys.stderr,
                )


def show(problems: dict[int, Problem]) -> None:
    today = date.today()
    log = list(read(LOG, Attempt.parse))
    done = {attempt.problem for attempt in log if attempt.day == today}
    # Without today's attempts, so that the list stays the same all day.
    past = [attempt for attempt in log if attempt.day < today]

    # PER_DAY at a time: when all of them are done, the next ones appear.
    for i, picks in enumerate(batched(plan(problems, past, today), PER_DAY)):
        if i > 0:
            print()
        for problem, retention in picks:
            mark = "x" if problem.id in done else " "
            why = "new" if retention is None else f"{retention:.0%}"
            print(
                f"[{mark}] {why:>4}  {problem.id:>4}. "
                f"{problem.title} ({problem.difficulty})"
            )
        if any(pick.problem.id not in done for pick in picks):
            break


def record(problem: int, grade: Grade, note: str) -> None:
    match LOG.read_bytes()[-1:]:
        case b"":
            start = LOG_HEADER
        case b"\n":
            start = ""
        case _:
            start = "\n"  # an edit by hand left it out
    note = " ".join(note.split()) or "-"
    with LOG.open("a", encoding="utf-8") as file:
        file.write(f"{start}{date.today()}\t{problem}\t{grade}\t{note}\n")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("problem", nargs="?", type=int)
    parser.add_argument("grade", nargs="?", type=int, choices=[*Grade], default=3)
    parser.add_argument("note", nargs="*")
    args = parser.parse_args()

    LOG.touch()  # a new user has none
    problems = {problem.id: problem for problem in read(PROBLEMS, Problem.parse)}
    if args.problem is not None:
        grade = Grade(args.grade)
        record(args.problem, grade, " ".join(args.note))
        if args.problem in problems:
            print(f"{args.problem}. {problems[args.problem].title}: {grade.label}\n")
        else:
            print(
                f"{args.problem}: {grade.label}, but it counts for no topic, "
                f"because it is not in {PROBLEMS.name}\n"
            )
    show(problems)


if __name__ == "__main__":
    main()
