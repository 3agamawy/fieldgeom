---
source_file: "tools/race.py"
type: "code"
community: "Community 68"
location: "L208"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_68
---

# prep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[race.py]] · [tools/race.py:208](vscode://file/C:/Users/3agamawy/fieldgeom/tools/race.py:208)

```python
# ---------------------------------------------------------------------------------- stages
def prep(folder, count):
    os.makedirs(f"{folder}/designs", exist_ok=True)
    files = []
    for name in DESIGNS:
        shape = walk(document(name), cq_make, cq_join)
        path = f"{folder}/designs/{name.split('/')[1]}.step"
        cq.exporters.export(cq.Workplane().add(shape), path)
        print(name, "solids", len(shape.Solids()), "faces", len(shape.Faces()), flush=True)
        files.append(path)
    steps = sorted(glob.glob(f"{ROOT}/samples/benchcad/edit-bench/steps/*.step"))
    files += random.Random(20261207).sample(steps, count)
    kept = []
    for path in files:
        shape = occt_open(path)
        if len(parts_of(shape, TopAbs_SOLID)) != 1:
            continue
        box = Bnd_Box()
        BRepBndLib.AddOptimal_s(shape, box, False, False)
        b = box.Get()
        rng = random.Random(os.path.basename(path))
        stem = os.path.splitext(os.path.basename(path))[0]
        with open(f"{folder}/{stem}.pts", "wb") as f:
            for _ in range(POINTS):
                f.write(struct.pack("3d", *(b[i] + (1.4 * rng.random() - 0.2) * (b[i + 3] - b[i])
                                            for i in range(3))))
        kept.append(path.replace("\\", "/"))
    json.dump(kept, open(f"{folder}/files.json", "w"), indent=1)
    print("parts with one solid:", len(kept), "of", len(files))
```
<!-- context:end -->

## Connections
- [[Json]] - `calls` [EXTRACTED]
- [[cadquery]] - `calls` [EXTRACTED]
- [[cq_join()]] - `indirect_call` [INFERRED]
- [[cq_make()]] - `indirect_call` [INFERRED]
- [[document()]] - `calls` [EXTRACTED]
- [[glob]] - `calls` [EXTRACTED]
- [[occt_open()]] - `calls` [EXTRACTED]
- [[os]] - `calls` [EXTRACTED]
- [[parts_of()]] - `calls` [EXTRACTED]
- [[race.py]] - `contains` [EXTRACTED]
- [[random]] - `calls` [EXTRACTED]
- [[struct]] - `calls` [EXTRACTED]
- [[walk()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_68