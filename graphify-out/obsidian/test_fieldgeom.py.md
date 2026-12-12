---
source_file: "python/test_fieldgeom.py"
type: "code"
community: "Community 32"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# test_fieldgeom.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [python/test_fieldgeom.py](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_fieldgeom.py) · 115 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-08 · `0b23567a3` · Simulations as a job of the engine and from Python, and a quicker table

Opening comment:

```python
"""Run by ctest: python test_fieldgeom.py <tests/data>. The same module an AI would call."""
```

> [!abstract]- Full source (115 lines)
> ```python
> """Run by ctest: python test_fieldgeom.py <tests/data>. The same module an AI would call."""
>
> import sys
> import time
> from pathlib import Path
>
> import numpy as np
>
> import fieldgeom as fg
>
> data = Path(sys.argv[1])
> engine = fg.Engine(threads=4)
> part = engine.load(data / "shape" / "block_with_hole.shape.json")
> clamp = engine.load(data / "shape" / "demo_block.shape.json")
> vise = engine.load(data / "step" / "milled_part.stp")
> assert part.is_design and not vise.is_design and len(part.sizes) == 1
> name, size = next(iter(part.sizes.items()))
>
> # Distances are those of the reference.
> rng = np.random.default_rng(7)
> low, high = part.box
> points = rng.uniform(low - 5, high + 5, (2000, 3))
> quick, error, exact = engine.distances(part, points)
> slow, slow_error, _ = engine.distances(part, points, within=0)
> assert exact.all() and (np.abs(quick - slow) <= error + slow_error).all()
>
> # Every answer says which face it belongs to, as one provenance record (step #1). The quick way
> # and the reference give the same record wherever both are sure of the nearest face.
> _, _, _, record = engine.distances(part, points, faces=True)
> _, _, _, slow_record = engine.distances(part, points, within=0, faces=True)
> role, node, face, placed = fg.face_id(record)
> assert record.dtype == np.uint64 and (role == 2).all(), "a design: faces of primitives"
> assert set(np.unique(node)) <= {1, 2} and (face < 6).all() and (placed == 0).all()
> clear = np.abs(quick) > error + slow_error + 1e-6
> assert (record[clear] == slow_record[clear]).mean() > 0.99
> assert fg.ROLES[int(role[0])] == "primitive_face" and len(fg.face_id_text(record[0])) == 16
> low_v, high_v = vise.box
> _, _, _, of_step = engine.distances(vise, rng.uniform(low_v - 5, high_v + 5, (500, 3)), faces=True)
> assert (fg.face_id(of_step)[0] == 1).all(), "a STEP file: faces of the file"
>
> tool = fg.ball_nose(radius=3, length=45, holder_radius=12, holder_length=60)
> assert 0 < tool.miss < 1.5
> runs, steps = 50, 64
> start = rng.uniform(low - 10, high + 10, (runs, 1, 3))
> places = start + rng.uniform(-1, 1, (runs, 1, 3)) * np.arange(steps)[None, :, None]
> axes = np.broadcast_to(rng.normal(size=(runs, 1, 3)) * (0.3, 0.3, 0) + (0, 0, 1), places.shape)
> motions = fg.Motions(tool, places, axes)
> around = [(clamp, (high[0] + 40, 0, 0)), (vise, (low[0] - 80, 0, 0))]
> values = size * np.linspace(1.0, 0.8, 200)
> values[17] = np.nan
>
> first = engine.simulate(part, motions, around, {name: values})
> assert first.clearance.shape == (200, runs) and first.prepared == 2
> assert list(first.problems) == [17] and not first.clear()[17].any()
> # The nearest face of each motion, as a record: the same node and face as the two arrays say.
> _, of_node, of_face, _ = fg.face_id(first.patch)
> named = first.patch != 0
> assert named.any() and (of_node == first.node)[named].all() and (of_face == first.face)[named].all()
> begin = time.perf_counter()
> again = engine.simulate(part, motions, around, {name: values})
> took = time.perf_counter() - begin
> assert again.prepared == 0 and not again.copied
> assert (again.clearance == first.clearance).all() and (again.at_least == first.at_least).all()
>
> # A changed part alone gives what it gives among the others.
> one = engine.simulate(part.changed(**{name: values[150]}), motions, around)
> assert (one.clearance[0] == first.clearance[150]).all() and (one.step[0] == first.step[150]).all()
>
> # The scores hold against distances asked one by one: no ball is nearer than they say.
> q = fg.turns_to(axes)
> w, v = q[..., None, :1], q[..., None, 1:]
> b = tool.balls[:, :3].astype(float)
> centres = places[:, :, None] + b + 2 * np.cross(v, w * b + np.cross(v, np.broadcast_to(b, (runs, steps) + b.shape)))
> least = np.full(runs, np.inf)
> for scene, at in [(part, (0, 0, 0))] + around:
>     d, e, _ = engine.distances(scene, (centres - np.array(at)).reshape(-1, 3))
>     least = np.minimum(least, (d.reshape(runs, steps, -1) - tool.balls[:, 3]).min(axis=(1, 2)))
> alone = engine.simulate(part, motions, around)
> assert (alone.at_least[0] <= least + 2e-3).all()
> assert (least <= alone.clearance[0] + alone.bound[0] + 2e-3).all()
>
> # The round features of an imported part (step #23): the engine's own list, the one the command
> # line and the service give.
> plate = engine.load(data / "step" / "plate_features.stp")
> found = plate.round_features()
> kinds = [f["kind"] for f in found["features"]]
> assert found["recognized"] + found["ambiguous"] + found["unsupported"] == len(kinds)
> assert found["recognized"] >= 6 and {"hole", "boss", "countersink"} <= set(kinds)
> assert all(f["state"] in ("recognized", "ambiguous", "unsupported") for f in found["features"])
> assert all(f["reason"] for f in found["features"] if f["state"] != "recognized")
> hole = next(
>     f
>     for f in found["features"]
>     if f["kind"] == "hole" and abs(f["from"][0] - 12) < 1e-9 and abs(f["from"][1] - 12) < 1e-9
> )
> assert hole["radius"] == 3.0 and hole["through"] and not hole["material"]
> assert hole["now"]["state"] == "ok" and not hole["now"]["edited"]
> assert part.round_features()["features"] == [], "a design has no imported solid"
> print(f"[ measured ] Python: {len(kinds)} round features of the plate, {found['recognized']} recognized")
>
> for bad in (
>     lambda: engine.load_bytes(b"nothing", "nothing.step"),
>     lambda: part.changed(no_such_size=1.0),
>     lambda: engine.simulate(vise, motions, sizes={name: [1.0]}),
> ):
>     try:
>         bad()
>     except fg.Error as e:
>         assert str(e)
>     else:
>         raise AssertionError("that should have failed")
> print(
>     f"[ measured ] Python: {len(values)} versions with {runs} motions of {steps} places and a "
>     f"fixture in {1e3 * took:.1f} ms on {again.device or 'the processor'}"
> )
> ```
<!-- context:end -->

## Connections
- [[Run by ctest python test_fieldgeom.py testsdata. The same module an AI…]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `imports` [EXTRACTED]
- [[numpy]] - `imports` [EXTRACTED]
- [[pathlib]] - `imports_from` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]
- [[time]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32