#!/usr/bin/env python3
"""Put the text behind each node into the notes of the graphify Obsidian vault.

graphify's notes hold a node's links and nothing else. This script adds a "Context" section to
each note: the definition of a code symbol, the passage of the document an idea comes from, the
reading-list entry of a paper, the picture itself, or the whole file with its recent commits.
Community notes get the files their members come from.

Run it with the graphify interpreter (any Python 3.10 or newer works), from any folder:

    & (Get-Content graphify-out\\.graphify_python) -I graphify-out\\enrich_vault.py

`graphify export obsidian` rewrites the notes it owns and so drops this section: run the script
again after every export. It replaces only its own marked section, so a second run changes
nothing.

It reads only files that git tracks, never anything under samples/ or out/, and never a PDF.
"""
from __future__ import annotations

import collections
import json
import os
import re
import subprocess
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
OUT = REPO / "graphify-out"
VAULT = OUT / "obsidian"
ASSETS = VAULT / "_assets"

START = "<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->"
END = "<!-- context:end -->"

BANNED_PREFIXES = ("samples/", "out/", "docs/refs/express/", "docs/refs/format/")
BANNED_SUFFIXES = (".pdf", ".stp", ".step")
IMAGE_SUFFIXES = (".png", ".jpg", ".jpeg", ".gif", ".svg", ".webp")

CODE_CAP = 80      # lines of one definition
EXCERPT_CAP = 60   # lines of one passage of a document
WINDOW_CAP = 25    # lines around one point of a page or a script
FULL_CAP = 3000    # lines of one whole file
LINE_CAP = 400     # characters of one line; pages carry long data lines
HISTORY = 10       # commits listed on the note of a file

LANG = {".cpp": "cpp", ".h": "cpp", ".hpp": "cpp", ".inc": "cpp", ".py": "python",
        ".ps1": "powershell", ".sh": "bash", ".js": "javascript", ".html": "html",
        ".cmake": "cmake", ".json": "json", ".yml": "yaml", ".yaml": "yaml"}
C_LIKE = {"cpp", "javascript", "html"}
HASH_COMMENT = {"python", "powershell", "bash", "cmake", "yaml"}
TEST_LABELS = {"TEST()", "TEST_F()", "TEST_P()", "TYPED_TEST()"}
STOP = set("the and for with from that this into when then than are was were has have not only "
           "each one two its their which what about over under after before".split())

HEAD_RE = re.compile(r"^(#{1,6})\s+(.*?)\s*#*\s*$")
ITEM_RE = re.compile(r"^(\s*)(?:[-*+]|\d+[.)])\s+")
FENCE_RE = re.compile(r"^\s*(`{3,}|~{3,})")
TABLE_RULE_RE = re.compile(r"^\s*\|?\s*:?-{3,}")
TEST_RE = re.compile(r"^\s*(?:TYPED_)?TEST(?:_F|_P)?\s*\(\s*(\w+)\s*,\s*(\w+)\s*\)")
LINK_RE = re.compile(r'(!?)\[([^\]]*)\]\(\s*<?([^)\s>]+)>?(?:\s+"[^"]*")?\s*\)')
TAG_RE = re.compile(r"(^|[\s(\[])#(?=[A-Za-z_])")
CODE_SPAN_RE = re.compile(r"(`+[^`]*`+)")
SCHEME_RE = re.compile(r"^[A-Za-z][A-Za-z0-9+.-]*:")
NOTE_RE = re.compile(r"---\n(.*?)\n---\n\n# ([^\n]*)\n", re.S)
FM_RE = re.compile(r'^(\w+): "(.*)"$', re.M)
BLOCK_RE = re.compile(re.escape(START) + r".*?" + re.escape(END) + r"\n\n", re.S)
H1_AFTER = re.compile(r"\A---\n.*?\n---\n\n# [^\n]*\n", re.S)
MEMBERS_AFTER = re.compile(r"^\*\*Members:\*\*[^\n]*\n", re.M)


def git(*args: str) -> str:
    return subprocess.run(["git", *args], cwd=REPO, capture_output=True, check=True,
                          text=True, encoding="utf-8", errors="replace").stdout


TRACKED = set(git("ls-files", "-z").split("\0")) - {""}
FILE_NOTE: dict[str, str] = {}   # repository path -> stem of the note of that file
NOTE_OF: dict[str, str] = {}     # node id -> stem of its note, where exactly one note fits
GROUPS: dict[str, list[dict]] = collections.defaultdict(list)
COMMITS: dict[str, list[tuple[str, ...]]] = collections.defaultdict(list)
REPORT: dict[str, list[str]] = collections.defaultdict(list)
_lines: dict[str, list[str] | None] = {}
_fences: dict[str, list[bool]] = {}
_assets: dict[str, str] = {}
_texts: dict[str, str] = {}


def allowed(path: str) -> bool:
    return (path in TRACKED and not path.startswith(BANNED_PREFIXES)
            and not path.lower().endswith(BANNED_SUFFIXES))


def lines_of(path: str) -> list[str] | None:
    if path not in _lines:
        file = REPO / path
        readable = allowed(path) and file.is_file() and not path.lower().endswith(IMAGE_SUFFIXES)
        _lines[path] = file.read_text(encoding="utf-8", errors="replace").splitlines() if readable else None
    return _lines[path]


def fences_of(path: str) -> list[bool]:
    """For each line of a Markdown file: is it inside a fenced code block (fences included)?"""
    if path not in _fences:
        flags, mark = [], ""
        for line in lines_of(path) or []:
            m = FENCE_RE.match(line)
            if not mark and m:
                mark = m.group(1)
                flags.append(True)
            elif (mark and m and m.group(1)[0] == mark[0] and len(m.group(1)) >= len(mark)
                  and not line.strip()[len(m.group(1)):].strip()):
                mark = ""
                flags.append(True)
            else:
                flags.append(bool(mark))
        _fences[path] = flags
    return _fences[path]


def lang_of(path: str) -> str:
    name = path.rsplit("/", 1)[-1]
    return "cmake" if name == "CMakeLists.txt" else LANG.get(os.path.splitext(name)[1].lower(), "text")


def line_no(location: object) -> int | None:
    m = re.match(r"L(\d+)", str(location or ""))
    return int(m.group(1)) if m else None


def key(n: dict) -> tuple[str, str, str]:
    return str(n.get("label") or n["id"]), n.get("source_file") or "", str(n.get("source_location") or "")


def is_file_node(n: dict) -> bool:
    src = n.get("source_file") or ""
    label = str(n.get("label") or "").replace("\\", "/")
    return (bool(src and label) and (src == label or src.endswith("/" + label))
            and str(n.get("source_location") or "L1") == "L1")


# ---- small Markdown helpers ---------------------------------------------------------------------

def vscode(path: str, line: int | None = None) -> str:
    return f"vscode://file/{(REPO / path).as_posix()}" + (f":{line}" if line else "")


def where(path: str, line: int | None = None, end: int | None = None) -> str:
    span = (f":{line}" + (f"-{end}" if end and end > line else "")) if line else ""
    return f"[{path}{span}]({vscode(path, line)})"


def doc_link(path: str) -> str:
    return f"[[{FILE_NOTE[path]}|{path}]]" if path in FILE_NOTE else f"`{path}`"


def clip(line: str) -> str:
    return line if len(line) <= LINE_CAP else line[:LINE_CAP] + " …"


def fence(lang: str, body: list[str]) -> list[str]:
    longest = max((len(run) for line in body for run in re.findall(r"`{3,}", line)), default=0)
    mark = "`" * max(3, longest + 1)
    return [mark + lang, *body, mark]


def callout(kind: str, title: str, body: list[str], folded: bool = False) -> list[str]:
    return [f"> [!{kind}]{'-' if folded else ''} {title}", *(f"> {line}" if line else ">" for line in body)]


def outside_code(line: str, change) -> str:
    parts = CODE_SPAN_RE.split(line)
    return "".join(part if k % 2 else change(part) for k, part in enumerate(parts))


def asset(path: str) -> str | None:
    """Copy a tracked picture into the vault once; return the name that embeds it."""
    if path not in _assets:
        if not (allowed(path) and path.lower().endswith(IMAGE_SUFFIXES) and (REPO / path).is_file()):
            return None
        name = path.rsplit("/", 1)[-1]
        if name in _assets.values():
            name = path.replace("/", "-")
        ASSETS.mkdir(exist_ok=True)
        data = (REPO / path).read_bytes()
        target = ASSETS / name
        if not target.is_file() or target.read_bytes() != data:
            target.write_bytes(data)
        _assets[path] = name
    return _assets[path]


def relink(m: re.Match, src: str, table: bool) -> str:
    """A Markdown link of a document, rewritten so that it works inside the vault."""
    bang, text, target = m.groups()
    if SCHEME_RE.match(target):
        return m.group(0)
    path = target.split("#", 1)[0].split("?", 1)[0]
    if not path:
        return text                                   # an anchor on the same page
    full = os.path.normpath(os.path.join(os.path.dirname(src), path)).replace("\\", "/")
    if bang:
        name = asset(full)
        return f"![[{name}]]" if name else text
    if full in FILE_NOTE:
        bar = "\\|" if table else "|"
        return f"[[{FILE_NOTE[full]}{bar}{text}]]" if text else f"[[{FILE_NOTE[full]}]]"
    return f"`{full}`" if not text or text.strip("`") == full else f"{text} (`{full}`)"


def prose(line: str, src: str, table: bool = False) -> str:
    """One line of Markdown made safe for the vault: no stray wiki-links or tags, working links."""
    line = outside_code(line, lambda part: part.replace("[[", "[\\["))
    line = LINK_RE.sub(lambda m: relink(m, src, table), line)
    return outside_code(line, lambda part: TAG_RE.sub(r"\1\\#", part))


# ---- code ---------------------------------------------------------------------------------------

def strip_code(line: str, lang: str) -> str:
    """The line without its strings and its comment, for counting brackets."""
    kept, quote, k = [], "", 0
    while k < len(line):
        c = line[k]
        if quote:
            if c == "\\":
                k += 2
                continue
            if c == quote:
                quote = ""
        elif (c in "\"'" or (c == "`" and lang in ("javascript", "html"))) and not (
                c == "'" and lang == "cpp" and k and line[k - 1].isalnum()):
            quote = c
        elif lang in C_LIKE and line.startswith("//", k):
            break
        elif lang in HASH_COMMENT and c == "#":
            break
        else:
            kept.append(c)
        k += 1
    return "".join(kept)


def is_comment(line: str, lang: str) -> bool:
    s = line.strip()
    if lang in HASH_COMMENT:
        return s.startswith("#")
    return s.startswith(("//", "/*", "*", "<!--"))


def block_end(lines: list[str], i: int, lang: str) -> int:
    """Index after the last line of the construct that starts on line i."""
    limit = min(len(lines), i + 400)
    if lang == "cpp" and lines[i].lstrip().startswith("#"):
        j = i
        while j < limit - 1 and lines[j].rstrip().endswith("\\"):
            j += 1
        return j + 1
    if lang == "python" and re.match(r"\s*(?:async\s+def|def|class)\b", lines[i]):
        base = len(lines[i]) - len(lines[i].lstrip())
        j, depth = i, 0
        while j < limit:                             # the header may run over several lines
            code = strip_code(lines[j], lang)
            depth += sum(map(code.count, "([{")) - sum(map(code.count, ")]}"))
            j += 1
            if depth <= 0 and code.rstrip().endswith(":"):
                break
        while j < limit and (not lines[j].strip() or len(lines[j]) - len(lines[j].lstrip()) > base):
            j += 1
        while j > i + 1 and not lines[j - 1].strip():
            j -= 1
        return j
    depth, opened = 0, False
    for j in range(i, limit):
        code = strip_code(lines[j], lang)
        for c in code:
            if c in "([{":
                depth += 1
                opened = opened or c == "{"
            elif c in ")]}":
                depth -= 1
                if c == "}" and opened and depth <= 0:
                    return j + 1
            elif c == ";" and depth <= 0 and lang != "python":
                return j + 1
        if depth <= 0 and not opened:
            if lang in C_LIKE and code.rstrip().endswith(","):
                return j + 1                         # one member of a list
            if lang not in C_LIKE and not code.rstrip().endswith(("\\", "`", ",", "(")):
                return j + 1                         # one statement of a script
    return limit


def definition(lines: list[str], i: int, lang: str, cap: int = CODE_CAP) -> tuple[list[str], int, int]:
    """The construct that starts on line i with the comment above it: (lines, first, end)."""
    a = i
    if lang == "cpp":                                # a return type or a macro on the line above
        while a > 0 and i - a < 2:
            s = lines[a - 1].strip()
            if not s or is_comment(s, lang) or s.startswith("#") or s.endswith((";", "{", "}", ":", ",", ")")):
                break
            a -= 1
    while a > 0 and (is_comment(lines[a - 1], lang) or lines[a - 1].strip().startswith(("template", "[["))
                     or (lang == "python" and lines[a - 1].strip().startswith("@"))):
        a -= 1
    b = block_end(lines, i, lang)
    return [clip(x) for x in lines[a:min(b, a + cap)]], a, b


def test_cases(lines: list[str], src: str) -> list[str]:
    found = []
    for k, line in enumerate(lines):
        m = TEST_RE.match(line)
        if not m:
            continue
        j = k
        while j > 0 and lines[j - 1].strip().startswith("//"):
            j -= 1
        said = " ".join(x.strip().lstrip("/").strip() for x in lines[j:k])
        found.append(f"- [`{m.group(1)}.{m.group(2)}`]({vscode(src, k + 1)})" + (f": {prose(said, src)}" if said else ""))
    return found or ["- none found"]


def opening_comment(lines: list[str], lang: str) -> list[str]:
    k = 0
    while k < len(lines) and (not lines[k].strip() or lines[k].startswith("#!") or lines[k].strip() == "#pragma once"):
        k += 1
    if lang == "python" and k < len(lines) and lines[k].lstrip()[:3] in ('"""', "'''"):
        quote, j = lines[k].lstrip()[:3], k
        if lines[k].count(quote) < 2:
            j += 1
            while j < len(lines) and quote not in lines[j]:
                j += 1
        return lines[k:min(j + 1, k + 30)]
    j = k
    while j < len(lines) and is_comment(lines[j], lang):
        j += 1
    return lines[k:min(j, k + 30)]


# ---- documents ----------------------------------------------------------------------------------

def words(text: str) -> set[str]:
    return {w for w in re.findall(r"[a-z0-9]+", text.lower()) if len(w) > 2 and w not in STOP}


def search(lines: list[str], label: str) -> int | None:
    """1-based number of the line that best matches the label, when one matches well."""
    want = words(label)
    best, at = 0, None
    for k, line in enumerate(lines):
        got = len(want & words(line + " " + (lines[k + 1] if k + 1 < len(lines) else "")))
        if got > best:
            best, at = got, k + 1
    return at if want and best >= max(2, len(want) // 3) else None


def md_bounds(lines: list[str], flags: list[bool], i: int) -> tuple[int, int, list[int]]:
    """[first, end) of the Markdown passage that holds line i, and the header rows of its table."""
    n = len(lines)
    if flags[i]:
        a, b = i, i + 1
        while a > 0 and flags[a - 1]:
            a -= 1
        while b < n and flags[b]:
            b += 1
        return a, b, []
    head = HEAD_RE.match(lines[i])
    if head:
        level, b = len(head.group(1)), i + 1
        while b < n and not (not flags[b] and (h := HEAD_RE.match(lines[b])) and len(h.group(1)) <= level):
            b += 1
        return i, b, []
    item = ITEM_RE.match(lines[i])
    if item:
        base, b = len(item.group(1)), i + 1
        while b < n:
            if not lines[b].strip():
                k = b + 1
                while k < n and not lines[k].strip():
                    k += 1
                if k < n and len(lines[k]) - len(lines[k].lstrip()) > base:
                    b = k
                    continue
                break
            if not flags[b]:
                nxt = ITEM_RE.match(lines[b])
                if HEAD_RE.match(lines[b]) or (nxt and len(nxt.group(1)) <= base):
                    break
            b += 1
        return i, b, []
    if lines[i].lstrip().startswith("|"):
        a, b = i, i + 1
        while a > 0 and lines[a - 1].lstrip().startswith("|"):
            a -= 1
        while b < n and lines[b].lstrip().startswith("|"):
            b += 1
        if i <= a + 1:
            return a, b, []                          # the header row: the whole table
        return i, i + 1, ([a, a + 1] if TABLE_RULE_RE.match(lines[a + 1]) else [a])
    a, b = i, i + 1
    while a > 0 and lines[a - 1].strip() and not flags[a - 1] and not HEAD_RE.match(lines[a - 1]):
        a -= 1
    while b < n and lines[b].strip() and not flags[b] and not HEAD_RE.match(lines[b]):
        b += 1
    return a, b, []


def trail(lines: list[str], flags: list[bool], i: int) -> list[str]:
    """The headings above line i, outermost first."""
    stack: list[tuple[int, str]] = []
    for k in range(i):
        h = None if flags[k] else HEAD_RE.match(lines[k])
        if h:
            level = len(h.group(1))
            stack = [s for s in stack if s[0] < level] + [(level, h.group(2))]
    return [text for _, text in stack]


def md_excerpt(lines: list[str], flags: list[bool], src: str, a: int, b: int, rows: list[int]) -> list[str]:
    out, open_mark = [], ""
    for k in rows + list(range(a, min(b, a + EXCERPT_CAP))):
        line = lines[k]
        if flags[k]:
            m = FENCE_RE.match(line)
            if m:
                open_mark = "" if open_mark else m.group(1)
            out.append(clip(line))
            continue
        h = HEAD_RE.match(line)
        out.append(f"**{prose(h.group(2), src)}**" if h else clip(prose(line, src, line.lstrip().startswith("|"))))
    if open_mark:
        out.append(open_mark)
    if b - a > EXCERPT_CAP:
        out += ["", f"*… {b - a - EXCERPT_CAP} more lines in the source.*"]
    return out


# ---- the section of each kind of note -----------------------------------------------------------

def external_context(group: list[dict]) -> list[str]:
    label = group[0]["label"]
    if any(x.get("_cpp_std") for x in group):
        return [f"`std::{label}` from the C++ standard library. It is not defined in this repository;"
                " the connections below show the code that uses it."]
    if all(x.get("external") for x in group):
        return [f"`<{label}>`, a header or library from outside this repository, included by the files"
                " in the connections below."]
    return ["A name the code uses that no scanned file defines (from outside the repository, or not"
            " resolved by graphify). The connections below show where it is used."]


def symbol_context(n: dict) -> list[str]:
    src, line = n["source_file"], line_no(n.get("source_location"))
    lang, lines = lang_of(src), lines_of(src)
    parts = []
    qual = n.get("_cpp_qualified")
    if qual and qual != n["label"]:
        parts.append(f"`{qual}`")
    if src in FILE_NOTE:
        parts.append(f"in [[{FILE_NOTE[src]}]]")
    parts.append(where(src, line))
    out = [" · ".join(parts)]
    if not lines:
        return out + ["", "The file could not be read."]
    if n["label"] in TEST_LABELS:
        return out + ["", "graphify keeps one node for all the test cases of a file. They are:", "",
                      *test_cases(lines, src)]
    if line and line <= len(lines):
        body, a, b = definition(lines, line - 1, lang)
        out += ["", *fence(lang, body)]
        if b - a > len(body):
            out.append(f"*… {b - a - len(body)} more lines: {where(src, a + 1, b)}*")
    dfile, dline = n.get("definition_file"), line_no(n.get("definition_location"))
    dlines = lines_of(dfile) if dfile else None
    if dlines and dline and dline <= len(dlines) and (dfile, dline) != (src, line):
        body, a, b = definition(dlines, dline - 1, lang_of(dfile))
        out += ["", f"Defined at {where(dfile, dline)}:", "", *fence(lang_of(dfile), body)]
    return out


def passage_context(n: dict) -> list[str]:
    src, label = n["source_file"], n["label"]
    lines = lines_of(src)
    if not lines:
        return [f"{doc_link(src)} could not be read."]
    line = line_no(n.get("source_location"))
    if not line or line > len(lines):
        line = search(lines, label)
        REPORT["passages found by search" if line else "no passage found"].append(label)
    if not line:
        return [f"No single passage matches; the whole file is on {doc_link(src)}."]
    i = line - 1
    while i < len(lines) - 1 and not lines[i].strip():
        i += 1
    if src.endswith(".md"):
        flags = fences_of(src)
        a, b, rows = md_bounds(lines, flags, i)
        if not words(label) & words(" ".join(lines[x] for x in rows + list(range(a, b)))):
            again = search(lines, label)
            if again and again - 1 != i:
                REPORT["passages moved to a better line"].append(f"{label} (L{i + 1} -> L{again})")
                i = again - 1
                a, b, rows = md_bounds(lines, flags, i)
        crumbs = trail(lines, flags, i + 1)
        if not flags[i] and HEAD_RE.match(lines[i]):
            crumbs = crumbs[:-1]                     # a heading's own text opens the excerpt
        title = " › ".join([doc_link(src), *(prose(t, src) for t in crumbs)])
        return [*callout("quote", title, md_excerpt(lines, flags, src, a, b, rows)), "",
                f"Open in VS Code: {where(src, i + 1)}"]
    lang = lang_of(src)
    code = strip_code(lines[i], lang)
    if "{" in code or (lang in HASH_COMMENT and "(" in code):
        body, a, b = definition(lines, i, lang, 40)
    else:
        a = i
        while a > 0 and is_comment(lines[a - 1], lang):
            a -= 1
        b = i + 1
        while b < len(lines) and lines[b].strip() and b - a < WINDOW_CAP:
            b += 1
        body = [clip(x) for x in lines[a:b]]
    return [f"From {doc_link(src)} · {where(src, a + 1, a + len(body))}", "", *fence(lang, body)]


def shown_in(name: str) -> list[str]:
    found = []
    for path in sorted(FILE_NOTE):
        if path.endswith((".md", ".html")) and allowed(path):
            if path not in _texts:
                _texts[path] = "\n".join(lines_of(path) or [])
            if name in _texts[path]:
                found.append(f"[[{FILE_NOTE[path]}|{path}]]")
    return found


def file_context(n: dict) -> list[str]:
    src = n["source_file"]
    if src.lower().endswith(IMAGE_SUFFIXES):
        name = asset(src)
        out = [f"Picture {where(src)}", ""]
        if name:
            out += [f"![[{name}]]", ""]
            users = shown_in(src.rsplit("/", 1)[-1])
            if users:
                out.append("Shown in: " + ", ".join(users))
        return out
    lines = lines_of(src)
    if lines is None:
        return [f"{where(src)} could not be read."]
    out = [f"File {where(src)} · {len(lines):,} lines"]
    commits = COMMITS.get(src, [])
    if commits:
        out += ["", "Recent commits:", ""]
        out += [f"- {date} · `{sha}` · {prose(subject, src)}" for sha, date, subject in commits[:HISTORY]]
        if len(commits) > HISTORY:
            out.append(f"- and {len(commits) - HISTORY} earlier")
    shown = lines[:FULL_CAP]
    if src.endswith(".md"):
        flags = fences_of(src)
        out += ["", "### Full text", ""]
        for k, line in enumerate(shown):
            h = None if flags[k] else HEAD_RE.match(line)
            if flags[k]:
                out.append(line)
            elif h:
                out.append("#" * min(6, len(h.group(1)) + 3) + " " + prose(h.group(2), src))
            else:
                out.append(prose(line, src, line.lstrip().startswith("|")))
    else:
        lang = lang_of(src)
        head = opening_comment(lines, lang)
        if head:
            out += ["", "Opening comment:", "", *fence(lang, [clip(x) for x in head])]
        out += ["", *callout("abstract", f"Full source ({len(lines):,} lines)",
                             fence(lang, [clip(x) for x in shown]), folded=True)]
    if len(lines) > FULL_CAP:
        out += ["", f"*Only the first {FULL_CAP:,} of {len(lines):,} lines are shown.*"]
    return out


def group_lines(node_id: str) -> list[str]:
    out = []
    for h in GROUPS.get(node_id, []):
        others = [f"[[{NOTE_OF[x]}]]" for x in h.get("nodes", []) if x != node_id and x in NOTE_OF]
        out.append(f"- {prose(str(h.get('label', '')), '')}" + (": with " + ", ".join(others) if others else ""))
    return ["", "Groups it belongs to:", "", *out] if out else []


def context(group: list[dict]) -> tuple[list[str], str]:
    n = group[0]
    src = n.get("source_file") or ""
    body = [f"**Why:** {prose(str(n['rationale']), src)}", ""] if n.get("rationale") else []
    if not src:
        kind, more = "external name", external_context(group)
    elif not allowed(src):
        kind, more = "not tracked by git", [f"`{src}` is not tracked by git, so nothing is copied from it."]
    elif is_file_node(n):
        kind, more = "whole file", file_context(n)
    elif n.get("file_type") == "code":
        kind, more = ("test list" if n["label"] in TEST_LABELS else "code"), symbol_context(n)
    else:
        kind, more = "document passage", passage_context(n)
    return ["## Context", "", *body, *more, *group_lines(n["id"])], kind


def community_context(members: list[dict]) -> list[str]:
    count = collections.Counter(m.get("source_file") or "" for m in members)
    out = ["Where its members come from:", ""]
    for src, c in sorted(count.items(), key=lambda x: (-x[1], x[0])):
        out.append(f"- {doc_link(src)}: {c}" if src else f"- names from outside the repository: {c}")
    return out


def put(path: Path, body: list[str], after: re.Pattern) -> bool:
    """Write the section into the note, in place of the one an earlier run wrote."""
    raw = path.read_bytes().decode("utf-8")
    text = BLOCK_RE.sub("", raw.replace("\r\n", "\n"))
    m = after.search(text)
    if not m:
        REPORT["notes with an unexpected layout"].append(path.name)
        return False
    pos = m.end() + (1 if text.startswith("\n", m.end()) else 0)
    new = text[:pos] + START + "\n" + "\n".join(body).rstrip("\n") + "\n" + END + "\n\n" + text[pos:]
    if "\r\n" in raw:
        new = new.replace("\n", "\r\n")
    if new == raw:
        return False
    path.write_bytes(new.encode("utf-8"))
    return True


def main() -> None:
    graph = json.loads((OUT / "graph.json").read_text(encoding="utf-8"))
    nodes = graph["nodes"]
    by_key: dict[tuple, list[dict]] = collections.defaultdict(list)
    for n in nodes:
        by_key[key(n)].append(n)
    notes: dict[tuple, list[Path]] = collections.defaultdict(list)
    communities: dict[str, Path] = {}
    for path in sorted(VAULT.glob("*.md")):
        text = path.read_bytes().decode("utf-8").replace("\r\n", "\n")
        if path.name.startswith("_COMMUNITY_"):
            m = re.search(r"^# (.*)$", text, re.M)
            if m:
                communities[m.group(1)] = path
            continue
        m = NOTE_RE.match(text)
        if m:
            fields = dict(FM_RE.findall(m.group(1)))
            notes[(m.group(2), fields.get("source_file", ""), fields.get("location", ""))].append(path)
    for n in nodes:
        found = notes.get(key(n), [])
        if len(found) == 1:
            NOTE_OF[n["id"]] = found[0].stem
    for n in nodes:
        if is_file_node(n) and n["id"] in NOTE_OF:
            FILE_NOTE.setdefault(n["source_file"], NOTE_OF[n["id"]])
    for h in graph.get("hyperedges") or []:
        for x in h.get("nodes", []):
            GROUPS[x].append(h)
    for record in git("log", "--date=short", "--format=%x1e%h%x1f%ad%x1f%s", "--name-only").split("\x1e")[1:]:
        head, _, names = record.partition("\n")
        commit = tuple(head.split("\x1f", 2))
        for name in names.splitlines():
            if name.strip():
                COMMITS[name.strip()].append(commit)

    kinds: collections.Counter = collections.Counter()
    changed = 0
    for k, paths in notes.items():
        group = by_key.get(k)
        if not group:
            kinds["note without a node"] += len(paths)
            continue
        body, kind = context(group)
        for path in paths:
            kinds[kind] += 1
            changed += put(path, body, H1_AFTER)
    members: dict[str, list[dict]] = collections.defaultdict(list)
    for n in nodes:
        members[str(n.get("community_name"))].append(n)
    for name, path in communities.items():
        if name not in members:
            REPORT["communities without members"].append(name)
        kinds["community"] += 1
        changed += put(path, ["## Context", "", *community_context(members.get(name, []))], MEMBERS_AFTER)

    print(f"notes: {sum(kinds.values())}, changed: {changed}, pictures copied: {len(_assets)}")
    for kind, count in kinds.most_common():
        print(f"  {kind}: {count}")
    for what, labels in REPORT.items():
        print(f"{what}: {len(labels)}" + "".join(f"\n  {x[:110]}" for x in labels[:8]))


if __name__ == "__main__":
    main()
