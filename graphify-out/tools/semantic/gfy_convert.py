"""Turn compact extraction notes into Graphify chunk files.

    python -I gfy_convert.py <project root> <notes folder> [--write]

Notes are files chunk_NN.txt. One item per line:

    F <alias> <path relative to the project> <lines read>     a file; makes the node "<alias>:" for it
    N <alias>:<slug> | <label> | <type> [| @<location>] [| <rationale>]
    E <source> <relation> <target> <confidence> <alias> [@<location>]
    H <alias>:<slug> | <label> | <relation> | <confidence> | <node> <node> <node> ...

A node is named "<alias>:<slug>" (its id is the file's path stem plus the slug), "<alias>:" (the
file itself) or a full id of the code map. Without --write the notes are only checked.
"""

import json
import re
import sys
from pathlib import Path

TYPES = {"d": "document", "p": "paper", "i": "image", "r": "rationale", "c": "concept", "k": "code"}
RELATIONS = {
    "ref": "references",
    "cite": "cites",
    "rel": "conceptually_related_to",
    "impl": "implements",
    "calls": "calls",
    "data": "shares_data_with",
    "sim": "semantically_similar_to",
    "why": "rationale_for",
}
CONFIDENCE = {
    "X": ("EXTRACTED", 1.0),
    "I95": ("INFERRED", 0.95),
    "I85": ("INFERRED", 0.85),
    "I75": ("INFERRED", 0.75),
    "I65": ("INFERRED", 0.65),
    "I55": ("INFERRED", 0.55),
    "A2": ("AMBIGUOUS", 0.2),
}
HYPER_RELATIONS = {"participate_in", "implement", "form"}
IMAGE_SUFFIXES = {".png", ".jpg", ".jpeg", ".gif", ".webp", ".svg"}


def stem_id(rel_path: str) -> str:
    parts = Path(rel_path).with_suffix("").as_posix().split("/")
    return "_".join(re.sub(r"[^a-z0-9]", "_", p.lower()) for p in parts)


def main() -> int:
    root = Path(sys.argv[1]).resolve()
    notes_dir = Path(sys.argv[2])
    write = "--write" in sys.argv[3:]
    out = root / "graphify-out"

    listed = [line for line in (out / ".graphify_uncached.txt").read_text(encoding="utf-8").splitlines() if line]
    by_rel = {Path(p).resolve().relative_to(root).as_posix(): p for p in listed}
    ast = json.loads((out / ".graphify_ast.json").read_text(encoding="utf-8"))
    ast_ids = {n["id"] for n in ast["nodes"]}

    errors: list[str] = []
    files: dict[str, dict] = {}  # alias -> {rel, abs, lines, chunk}
    nodes: dict[str, dict] = {}  # id -> node
    chunks: dict[int, dict] = {}
    pending_edges: list[tuple[int, str, dict, str, str]] = []
    pending_hyper: list[tuple[int, str, dict, list[str]]] = []

    def resolve(token: str, where: str) -> str | None:
        if ":" in token:
            alias, slug = token.split(":", 1)
            if alias not in files:
                errors.append(f"{where}: unknown alias in '{token}'")
                return None
            base = stem_id(files[alias]["rel"])
            if slug and not re.fullmatch(r"[a-z0-9_]+", slug):
                errors.append(f"{where}: bad slug in '{token}'")
                return None
            return base + ("_" + slug if slug else "")
        return token

    for path in sorted(notes_dir.glob("chunk_*.txt")):
        number = int(re.search(r"chunk_(\d+)", path.name).group(1))
        chunk = chunks.setdefault(number, {"nodes": [], "edges": [], "hyperedges": [], "coverage": {}})
        for line_no, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
            line = raw.strip()
            where = f"{path.name}:{line_no}"
            if not line or line.startswith("#"):
                continue
            kind, _, rest = line.partition(" ")
            rest = rest.strip()
            if kind == "F":
                alias, rel, count = rest.split()
                if alias in files:
                    errors.append(f"{where}: alias '{alias}' used twice")
                    continue
                if rel not in by_rel:
                    errors.append(f"{where}: '{rel}' is not in the list of files to extract")
                    continue
                absolute = by_rel[rel]
                files[alias] = {"rel": rel, "abs": absolute, "lines": int(count), "chunk": number}
                is_image = Path(rel).suffix.lower() in IMAGE_SUFFIXES
                if not is_image:
                    with open(absolute, encoding="utf-8", errors="replace") as handle:
                        total = sum(1 for _ in handle)
                    if int(count) != total:
                        errors.append(f"{where}: {rel} has {total} lines, the notes say {count} were read")
                    chunk["coverage"][absolute] = int(count)
                node_id = stem_id(rel)
                file_type = "image" if is_image else "paper" if rel == "docs/refs/MISSING.md" else "document"
                nodes[node_id] = {
                    "id": node_id,
                    "label": Path(rel).name if rel.count("/") == 0 else "/".join(rel.split("/")[-2:]),
                    "file_type": file_type,
                    "source_file": absolute,
                    "source_location": None,
                    "source_url": None,
                    "captured_at": None,
                    "author": None,
                    "contributor": None,
                }
                chunk["nodes"].append(nodes[node_id])
            elif kind == "N":
                fields = [f.strip() for f in rest.split(" | ")]
                if len(fields) < 3:
                    errors.append(f"{where}: a node needs name | label | type")
                    continue
                token, label, type_key = fields[0], fields[1], fields[2]
                location, rationale = None, None
                for extra in fields[3:]:
                    if extra.startswith("@"):
                        location = extra[1:]
                    elif extra:
                        rationale = extra
                alias = token.split(":", 1)[0]
                node_id = resolve(token, where)
                if node_id is None:
                    continue
                if type_key not in TYPES:
                    errors.append(f"{where}: unknown type '{type_key}'")
                    continue
                if node_id in nodes or node_id in ast_ids:
                    errors.append(f"{where}: node id '{node_id}' exists already")
                    continue
                node = {
                    "id": node_id,
                    "label": label,
                    "file_type": TYPES[type_key],
                    "source_file": files[alias]["abs"],
                    "source_location": location,
                    "source_url": None,
                    "captured_at": None,
                    "author": None,
                    "contributor": None,
                }
                if rationale:
                    node["rationale"] = rationale
                nodes[node_id] = node
                chunk["nodes"].append(node)
            elif kind == "E":
                words = rest.split()
                if len(words) not in (5, 6):
                    errors.append(f"{where}: an edge needs source relation target confidence alias [@location]")
                    continue
                source, relation, target, conf, alias = words[:5]
                location = words[5][1:] if len(words) == 6 and words[5].startswith("@") else None
                if relation not in RELATIONS or conf not in CONFIDENCE or alias not in files:
                    errors.append(f"{where}: unknown relation, confidence or alias")
                    continue
                edge = {
                    "relation": RELATIONS[relation],
                    "confidence": CONFIDENCE[conf][0],
                    "confidence_score": CONFIDENCE[conf][1],
                    "source_file": files[alias]["abs"],
                    "source_location": location,
                    "weight": 1.0,
                }
                pending_edges.append((number, where, edge, source, target))
            elif kind == "G":
                # G <relation> <confidence> <alias> <source> <target> <target> ...: one edge per target
                words = rest.split()
                if len(words) < 5 or words[0] not in RELATIONS or words[1] not in CONFIDENCE or words[2] not in files:
                    errors.append(f"{where}: a group needs relation confidence alias source targets")
                    continue
                for target in words[4:]:
                    edge = {
                        "relation": RELATIONS[words[0]],
                        "confidence": CONFIDENCE[words[1]][0],
                        "confidence_score": CONFIDENCE[words[1]][1],
                        "source_file": files[words[2]]["abs"],
                        "source_location": None,
                        "weight": 1.0,
                    }
                    pending_edges.append((number, where, edge, words[3], target))
            elif kind == "H":
                fields = [f.strip() for f in rest.split(" | ")]
                if len(fields) != 5:
                    errors.append(f"{where}: a hyperedge needs name | label | relation | confidence | nodes")
                    continue
                token, label, relation, conf, members = fields
                alias = token.split(":", 1)[0]
                hyper_id = resolve(token, where)
                if hyper_id is None or relation not in HYPER_RELATIONS or conf not in CONFIDENCE:
                    errors.append(f"{where}: bad hyperedge")
                    continue
                hyper = {
                    "id": hyper_id,
                    "label": label,
                    "relation": relation,
                    "confidence": CONFIDENCE[conf][0],
                    "confidence_score": CONFIDENCE[conf][1],
                    "source_file": files[alias]["abs"],
                }
                pending_hyper.append((number, where, hyper, members.split()))
            else:
                errors.append(f"{where}: unknown line kind '{kind}'")

    known = set(nodes) | ast_ids
    for number, where, edge, source, target in pending_edges:
        ends = []
        for token in (source, target):
            node_id = resolve(token, where)
            if node_id is not None and node_id not in known:
                errors.append(f"{where}: no node '{node_id}'")
                node_id = None
            ends.append(node_id)
        if None in ends:
            continue
        if ends[0] == ends[1]:
            errors.append(f"{where}: an edge from a node to itself")
            continue
        chunks[number]["edges"].append({"source": ends[0], "target": ends[1], **edge})
    for number, where, hyper, members in pending_hyper:
        ids = [resolve(m, where) for m in members]
        missing = [m for m, i in zip(members, ids) if i is None or i not in known]
        if missing or len(ids) < 3:
            errors.append(f"{where}: hyperedge members missing or fewer than three: {missing}")
            continue
        chunks[number]["hyperedges"].append({**hyper, "nodes": ids})

    for number, chunk in sorted(chunks.items()):
        if len(chunk["hyperedges"]) > 3:
            errors.append(f"chunk {number}: more than three hyperedges")
        linked = {e["source"] for c in chunks.values() for e in c["edges"]} | {
            e["target"] for c in chunks.values() for e in c["edges"]
        }
        lonely = [n["id"] for n in chunk["nodes"] if n["id"] not in linked]
        print(
            f"chunk {number:02d}: {len(chunk['coverage'])} text files, {len(chunk['nodes'])} nodes, "
            f"{len(chunk['edges'])} edges, {len(chunk['hyperedges'])} hyperedges, {len(lonely)} nodes without an edge"
        )
        if lonely:
            print("   without an edge: " + " ".join(lonely[:12]) + (" ..." if len(lonely) > 12 else ""))

    done = {f["abs"] for f in files.values()}
    left = [rel for rel, absolute in by_rel.items() if absolute not in done]
    print(f"files in the notes: {len(done)} of {len(listed)}; not yet covered: {len(left)}")
    if errors:
        print(f"{len(errors)} error(s):")
        for message in errors:
            print("  " + message)
        return 1
    if write:
        for number, chunk in sorted(chunks.items()):
            body = {**chunk, "input_tokens": 0, "output_tokens": 0}
            target = out / f".graphify_chunk_{number:02d}.json"
            target.write_text(json.dumps(body, indent=1, ensure_ascii=False), encoding="utf-8")
        print(f"wrote {len(chunks)} chunk file(s) to {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
