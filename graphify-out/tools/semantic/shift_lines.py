"""Moves the line numbers of the notes of one document after lines were added to it.

A note line ends with "| @L<n>" or carries it before a rationale: the line of the document the
note is about. When lines are added to a document, every note below them points too high up.
This moves them, so that nobody has to edit a hundred numbers by hand.

    python -I shift_lines.py <alias> <first_line>:<added> [<first_line>:<added> ...]

<first_line> is a line number of the document BEFORE the change: every note of <alias> at that
line or below moves down by <added>. Several pairs add up. Also sets the line count of the
document's F line. Run it from the fieldgeom folder, then check `git diff`.
"""

import pathlib
import re
import sys

HERE = pathlib.Path(__file__).resolve().parent


def main() -> int:
    if len(sys.argv) < 3:
        print(__doc__)
        return 1
    alias = sys.argv[1]
    moves = sorted((int(a), int(b)) for a, b in (pair.split(":") for pair in sys.argv[2:]))
    note = re.compile(r"^(N " + re.escape(alias) + r":[^|]*\|.*?\| @L)(\d+)(.*)$")
    counted = re.compile(r"^(F " + re.escape(alias) + r" \S+ )(\d+)\s*$")
    changed = 0
    for path in sorted(HERE.glob("chunk_*.txt")):
        # Bytes in, bytes out: the line ends of the file stay as they are.
        lines = path.read_bytes().decode("utf-8").split("\n")
        for i, whole in enumerate(lines):
            end = "\r" if whole.endswith("\r") else ""
            line = whole[: len(whole) - len(end)]
            found = counted.match(line)
            if found:
                total = int(found.group(2)) + sum(added for _, added in moves)
                lines[i] = found.group(1) + str(total) + end
                print(f"{path.name}: {line} -> {total}")
                continue
            found = note.match(line)
            if not found:
                continue
            at = int(found.group(2))
            to = at + sum(added for first, added in moves if at >= first)
            if to != at:
                lines[i] = found.group(1) + str(to) + found.group(3) + end
                changed += 1
        path.write_bytes("\n".join(lines).encode("utf-8"))
    print(f"{alias}: {changed} notes moved")
    return 0


if __name__ == "__main__":
    sys.exit(main())
