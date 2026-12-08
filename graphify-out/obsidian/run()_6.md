---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L238"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# run()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:238](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:238)

```python
def run(folder):
    ours = {}
    for line in open(f"{folder}/fg.jsonl", encoding="utf-8"):
        row = json.loads(line)
        ours[row["name"]] = row
    designs = {n.split("/")[1]: n for n in DESIGNS}
    done = set()
    if os.path.exists(f"{folder}/occt.jsonl"):
        done = {json.loads(l)["name"] for l in open(f"{folder}/occt.jsonl")}
    with mp.Pool(WORKERS) as pool, open(f"{folder}/occt.jsonl", "a") as out:
        for path in json.load(open(f"{folder}/files.json")):
            name = os.path.splitext(os.path.basename(path))[0]
            mine = ours.get(name, {})
            # A part that our engine cannot answer everywhere is no fair comparison.
            if name in done or not mine.get("ok") or mine["sure"] != mine["points"]:
                continue
            raw = open(f"{folder}/{name}.pts", "rb").read()
            points = list(struct.iter_unpack("3d", raw))
            row = {"name": name}
            row["open_occt"], shape = middle(lambda: occt_open(path))
            row["open_cq"], _ = middle(lambda: cq.importers.importStep(path))
            if name in designs:
                doc = document(designs[name])
                row["build_occt"], built = middle(lambda: walk(doc, occt_make, occt_join))
                row["build_cq"], _ = middle(lambda: walk(doc, cq_make, cq_join))
                row["faces_built"] = len(parts_of(built, TopAbs_FACE))
            row["faces"] = len(parts_of(shape, TopAbs_FACE))

            def draw(work):
                times = []
                for _ in range(3):
                    BRepTools.Clean_s(shape)
                    start = time.perf_counter()
                    work()
                    times.append(time.perf_counter() - start)
                return sorted(times)[1]
            tol = mine["tolerance"]
            row["draw_occt"] = draw(lambda: BRepMesh_IncrementalMesh(shape, tol, False, 0.5, True))
            row["draw_cq"] = draw(lambda: cq.Shape.cast(shape).tessellate(tol, 0.5))
            row["ask_occt"], a = ask(pool, "occt", path, points)
            row["ask_cq"], b = ask(pool, "cq", path, points)
            worst = [0.0, 0.0, 0.0]
            off = 0
            tags = [name] + ([name + ".shape"] if name in designs else [])
            for n, tag in enumerate(tags):
                for k, (slow, fast, _) in enumerate(
                        struct.iter_unpack("3d", open(f"{folder}/{tag}.ans", "rb").read())):
                    worst[n] = max(worst[n], abs(slow - a[k]), abs(fast - a[k]))
                    off += abs(slow - a[k]) > 1e-3 or abs(fast - a[k]) > 1.1e-3
            worst[2] = max(abs(x - y) for x, y in zip(a, b))
            row.update(off=off, worst_step=worst[0], worst_design=worst[1], worst_cq=worst[2])
            out.write(json.dumps(row) + "\n")
            out.flush()
            print(name, {k: round(v, 4) for k, v in row.items() if k != "name"}, flush=True)
```
<!-- context:end -->

## Connections
- [[Json]] - `calls` [EXTRACTED]
- [[ask()_2]] - `calls` [EXTRACTED]
- [[cq_join()]] - `indirect_call` [INFERRED]
- [[cq_make()]] - `indirect_call` [INFERRED]
- [[document()]] - `calls` [EXTRACTED]
- [[draw()_2]] - `contains` [EXTRACTED]
- [[middle()]] - `calls` [EXTRACTED]
- [[multiprocessing]] - `calls` [EXTRACTED]
- [[occt_join()]] - `indirect_call` [INFERRED]
- [[occt_make()]] - `indirect_call` [INFERRED]
- [[occt_open()]] - `calls` [EXTRACTED]
- [[parts_of()]] - `calls` [EXTRACTED]
- [[race.py]] - `contains` [EXTRACTED]
- [[struct]] - `calls` [EXTRACTED]
- [[walk()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68