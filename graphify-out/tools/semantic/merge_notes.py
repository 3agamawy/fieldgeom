"""Merge the notes of this folder into the knowledge graph. Free: no LLM is called.

    <graphify's python> -I graphify-out/tools/semantic/merge_notes.py      (from the fieldgeom folder)

The notes (chunk_*.txt, see gfy_convert.py) are what was read out of the documents by hand. When a
document changes, its lines in the notes are brought up to date from the git diff, and this script
puts them into graphify-out/graph.json. It follows the "--update" runbook of the graphify skill:

  1. ask graphify which documents wait for their semantic extraction;
  2. convert ALL notes. A document's nodes are replaced as a whole, so converting every file again
     changes nothing for a document whose notes did not change;
  3. merge them into the graph, write it back and stamp the manifest, so that the free refresh
     (graphify update) leaves these documents alone until they change again.

Afterwards run graphify-out/refresh.ps1: it clusters again, writes the report and the vault.
"""

import json
import subprocess
import sys
from pathlib import Path

from graphify.build import build_merge
from graphify.cli import _stamped_manifest_files
from graphify.cluster import cluster
from graphify.detect import detect_incremental, save_manifest
from graphify.export import to_json
from graphify.llm import _stamp_semantic_origin
from graphify.paths import out_path
from graphify.watch import _read_build_excludes, _read_build_gitignore

SEMANTIC = ("document", "paper", "image")


def main() -> int:
    root = Path.cwd().resolve()
    out = root / "graphify-out"
    notes = Path(__file__).resolve().parent
    graph_path = out / "graph.json"
    if not graph_path.exists():
        print("run this from the fieldgeom folder: graphify-out/graph.json was not found")
        return 1

    incremental = detect_incremental(
        root, extra_excludes=_read_build_excludes(out_path()), gitignore=_read_build_gitignore(out_path())
    )
    waiting = sorted(f for kind in SEMANTIC for f in incremental.get("new_files", {}).get(kind, []))

    # The files the notes cover, by their path in the project.
    covered: list[str] = []
    for path in sorted(notes.glob("chunk_*.txt")):
        for line in path.read_text(encoding="utf-8").splitlines():
            if line.startswith("F "):
                covered.append(line.split()[2])
    in_notes = set(covered)
    relative = {f: Path(f).resolve().relative_to(root).as_posix() for f in waiting}
    print(f"documents waiting for their notes: {len(waiting)}")
    for f in waiting:
        print(f"  {relative[f]}" + ("" if relative[f] in in_notes else "   <- NOT in the notes"))

    # What gfy_convert.py reads: the files to extract, and the ids that exist outside the notes.
    graph = json.loads(graph_path.read_text(encoding="utf-8"))
    before = len(graph["nodes"])
    others = [{"id": n["id"]} for n in graph["nodes"] if n.get("source_file") not in in_notes]
    scratch = [out / ".graphify_uncached.txt", out / ".graphify_ast.json"]
    scratch[0].write_text("\n".join(str(root / rel) for rel in covered) + "\n", encoding="utf-8")
    scratch[1].write_text(json.dumps({"nodes": others}), encoding="utf-8")
    try:
        converted = subprocess.run(
            [sys.executable, "-I", str(notes / "gfy_convert.py"), str(root), str(notes), "--write"], check=False
        )
        if converted.returncode != 0:
            print("the notes have errors: nothing was merged")
            return 1
        new = {"nodes": [], "edges": [], "hyperedges": [], "input_tokens": 0, "output_tokens": 0}
        for path in sorted(out.glob(".graphify_chunk_*.json")):
            chunk = json.loads(path.read_text(encoding="utf-8"))
            for key in ("nodes", "edges", "hyperedges"):
                new[key] += chunk.get(key, [])
            scratch.append(path)
        _stamp_semantic_origin(new)

        merged = build_merge([new], graph_path=str(graph_path), prune_sources=None, root=str(root), directed=False)
        if not to_json(merged, cluster(merged), str(graph_path), force=True):
            print("graph.json was not written")
            return 1
        print(f"graph: {before} nodes before, {merged.number_of_nodes()} after, {merged.number_of_edges()} edges")

        # Only what the notes cover is stamped: a waiting document outside the notes stays waiting.
        stamped = _stamped_manifest_files(incremental["files"], new, root, partial_source_files=set())
        scan = {f for files in incremental["files"].values() for f in files}
        save_manifest(stamped, root=root, scan_corpus=scan)
        print("manifest saved. Now run graphify-out/refresh.ps1")
    finally:
        for path in scratch:
            path.unlink(missing_ok=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
