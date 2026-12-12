---
source_file: "python/test_shapes.py"
type: "code"
community: "Community 293"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# test_shapes.py

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [python/test_shapes.py](vscode://file/C:/Users/3agamawy/fieldgeom/python/test_shapes.py) · 232 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```python
"""Run by ctest: python test_shapes.py <tests/data>.

Shapes written in Python, saved as shape files of version 1 and read by the engine
(docs/specs/STEPS_1_TO_7.md, step #20 first part, marks 83 to 87).
"""
```

> [!abstract]- Full source (232 lines)
> ```python
> """Run by ctest: python test_shapes.py <tests/data>.
>
> Shapes written in Python, saved as shape files of version 1 and read by the engine
> (docs/specs/STEPS_1_TO_7.md, step #20 first part, marks 83 to 87).
> """
>
> import importlib.util
> import json
> import os
> import subprocess
> import sys
> import tempfile
> from pathlib import Path
>
> import numpy as np
>
> import fieldgeom as fg
> from fieldgeom import shapes
>
> data = Path(sys.argv[1])
> here = Path(__file__).resolve().parent
> repository = here.parent
>
>
> def module_at(path):
>     spec = importlib.util.spec_from_file_location(path.stem, path)
>     module = importlib.util.module_from_spec(spec)
>     spec.loader.exec_module(module)
>     return module
>
>
> schema_check = module_at(repository / "tools" / "check_shape_schema.py")
> schema = schema_check.strict_json((repository / "docs" / "specs" / "shape_v1.schema.json").read_text("utf-8"))
> written = []  # every text Python wrote here: each must be valid against the schema
>
>
> def text_of(design, root):
>     text = design.to_json(root)
>     written.append(text)
>     return text
>
>
> # --- mark 83: the same file -------------------------------------------------------------------
> # Two examples as scripts a person would write.
> EXAMPLES = ("block_with_hole", "one_of_everything")
> for name in EXAMPLES:
>     design, part = module_at(here / "examples" / (name + ".py")).build()
>     stored = (data / "shape" / (name + ".shape.json")).read_bytes()
>     assert text_of(design, part).encode() == stored, name + ": not the bytes of the stored file"
>
>
> def whole(text):
>     """A whole number of the file. "-0" keeps its sign, as the engine keeps it."""
>     return -0.0 if text.startswith("-") and text.strip("-0") == "" else int(text)
>
>
> def rebuilt(text):
>     """The file once more, node by node through the functions of the module. None and a reason
>     when this part of step #20 cannot write it yet."""
>     doc = json.loads(text, parse_int=whole)
>     if "features" in doc or "datums" in doc:
>         return None, "feature records"
>     if "next_ids" in doc:
>         return None, "ids that were given out and removed"
>     d = shapes.Design()
>     params, made = {}, {}
>     for at, p in enumerate(doc.get("params", []), start=1):
>         if p["id"] != at:
>             return None, "ids with gaps"
>         params[at] = d.param(p.get("name", ""), p["value"])
>     for at, n in enumerate(doc["nodes"], start=1):
>         if n["id"] != at:
>             return None, "ids with gaps"
>         if n.get("resources"):
>             return None, "an imported solid"
>         if any(i not in made for i in n.get("inputs", [])):
>             return None, "an input that comes later in the file"
>         numbers = [params[a["param"]] if isinstance(a, dict) else a for a in n.get("args", [])]
>         made[at] = d.node(n["kind"], [made[i] for i in n.get("inputs", [])], numbers,
>                           n.get("name", ""), n.get("suppressed", False))
>     return text_of(d, made[doc["root"]]), ""
>
>
> same, left = 0, {}
> for folder in ("shape", "oracle"):
>     for path in sorted((data / folder).glob("*.shape.json")):
>         stored = path.read_bytes()
>         again, why = rebuilt(stored.decode("utf-8"))
>         if again is None:
>             left[why] = left.get(why, 0) + 1
>             continue
>         assert again.encode() == stored, path.name + ": rebuilt, it is not the bytes of the file"
>         same += 1
> print("[ measured ] rebuilt through the Python functions: %d files, the same bytes; left out: %s"
>       % (same, ", ".join("%d with %s" % (n, why) for why, n in sorted(left.items())) or "none"))
> assert same >= 12, "too few files could be rebuilt for the mark to mean anything"
>
> # --- mark 84: repeatable ----------------------------------------------------------------------
> design, part = module_at(here / "examples" / "one_of_everything.py").build()
> assert design.to_json(part) == design.to_json(part)
> with tempfile.TemporaryDirectory() as folder:
>     runs = set()
>     for seed in ("0", "1", "4242"):
>         out = Path(folder) / ("run_" + seed + ".shape.json")
>         env = dict(os.environ, PYTHONHASHSEED=seed, PYTHONPATH=str(here))
>         subprocess.run([sys.executable, str(here / "examples" / "one_of_everything.py"), str(out)],
>                        env=env, check=True)
>         runs.add(out.read_bytes())
>     assert runs == {(data / "shape" / "one_of_everything.shape.json").read_bytes()}
> print("[ measured ] one script run 3 times in new processes: the same bytes")
>
> # --- mark 85: the engine reads it -------------------------------------------------------------
> engine = fg.Engine(threads=4)
> rng = np.random.default_rng(20)
>
>
> def same_answers(mine, theirs, what):
>     low, high = theirs.box
>     points = rng.uniform(low - 5, high + 5, (4000, 3))
>     for within in (0, 0.001):
>         a = engine.distances(mine, points, within=within, faces=True)
>         b = engine.distances(theirs, points, within=within, faces=True)
>         assert all(np.array_equal(x, y) for x, y in zip(a, b)), what
>     return len(points)
>
>
> points = 0
> with tempfile.TemporaryDirectory() as folder:
>     for name in EXAMPLES:
>         design, part = module_at(here / "examples" / (name + ".py")).build()
>         path = Path(folder) / (name + ".shape.json")
>         design.save(path, part)
>         points += same_answers(engine.load(path), engine.load(data / "shape" / (name + ".shape.json")), name)
>
> # The same part written by hand, in another layout and with nothing optional, and with the short
> # forms of Python.
> BY_HAND = b"""{"nodes": [
>   {"id": 1, "kind": "box", "args": [60.0, 40, 2e1]},
>   {"id": 2, "kind": "cylinder", "args": [{"param": 1}, 30]},
>   {"id": 3, "kind": "transform", "inputs": [2], "args": [-22, 0, 0]},
>   {"id": 4, "kind": "sphere", "args": [12]},
>   {"id": 5, "kind": "transform", "inputs": [4], "args": [30, 20, 10]},
>   {"id": 6, "kind": "difference", "inputs": [1, 3]},
>   {"id": 7, "kind": "union", "inputs": [6, 5]}],
>  "params": [{"id": 1, "name": "hole", "value": 8}], "root": 7, "schema_version": 1}"""
> d = shapes.Design()
> hole = d.param("hole", 8)
> block = d.box(60, 40, 20)
> drill = d.cylinder(hole, 30).move(-22, 0, 0)
> ball = d.sphere(12).move(30, 20, 10)
> short = (block - drill) | ball
> points += same_answers(engine.load_bytes(text_of(d, short).encode(), "short.shape.json"),
>                        engine.load_bytes(BY_HAND, "by_hand.shape.json"), "the short forms")
> print("[ measured ] written in Python and read by the engine: %d points, twice each, the "
>       "distances, bounds and faces of the hand-written file bit for bit" % points)
>
> # --- mark 86: parameters ----------------------------------------------------------------------
> scenes = {}
> for size in (10.0, 12.5):
>     d = shapes.Design()
>     hole = d.param("hole_diameter", size)
>     part = d.box(40, 30, 12, name="block") - d.cylinder(hole, 20, name="drill")
>     scenes[size] = engine.load_bytes(text_of(d, part).encode(), "block.shape.json")
>     assert dict(scenes[size].sizes) == {"hole_diameter": size}
>     # The middle of the hole is outside the part, half a diameter from the wall. A point 1 mm
>     # behind the wall is 1 mm inside.
>     value, error, exact = engine.distances(scenes[size], [[0, 0, 0], [size / 2 + 1, 0, 0]], within=0)
>     assert exact.all() and abs(value[0] - size / 2) <= error[0] and abs(value[1] + 1) <= error[1], size
> # The engine changes the same parameter by its name, and gets the part Python writes with it.
> probe = rng.uniform(-25, 25, (2000, 3))
> a = engine.distances(scenes[10.0].changed(hole_diameter=12.5), probe, within=0)
> b = engine.distances(scenes[12.5], probe, within=0)
> assert all(np.array_equal(x, y) for x, y in zip(a, b))
> # A turn means what it says: a rod along z, turned a quarter about x, lies along y.
> d = shapes.Design()
> rod = d.cylinder(10, 60).turn("x", 90)
> value, error, _ = engine.distances(engine.load_bytes(text_of(d, rod).encode(), "rod.shape.json"),
>                                    [[0, 25, 0], [0, 0, 25], [0, 32, 0]], within=0)
> assert abs(value[0] + 5) <= error[0] and abs(value[1] - 20) <= error[1] and abs(value[2] - 2) <= error[2]
> print("[ measured ] a parameter of 10 and of 12.5 mm: the wall is 5 and 6.25 mm from the axis; "
>       "changed by name in the engine: 2000 distances bit for bit those of the file written anew")
>
> # --- mark 87: mistakes are said ---------------------------------------------------------------
> d, other = shapes.Design(), shapes.Design()
> size = d.param("size", 4)
> block = d.box(1, 2, 3)
> mistakes = {
>     "a sphere with two sizes": lambda: d.node("sphere", numbers=(1, 2)),
>     "a box with two sizes": lambda: d.node("box", numbers=(1, 2)),
>     "a box with an input": lambda: d.node("box", inputs=(block,), numbers=(1, 2, 3)),
>     "an input that is a number": lambda: d.union(block, 5),
>     "an input that is a name": lambda: d.difference(block, "drill"),
>     "a difference of one shape": lambda: d.difference(block),
>     "a name used twice for a parameter": lambda: d.param("size", 5),
>     "a parameter of another design": lambda: d.sphere(other.param("size", 4)),
>     "a shape of another design": lambda: d.union(block, other.sphere(3)),
>     "a formula with a parameter": lambda: d.sphere(size * 2),
>     "a formula with a parameter, the other way round": lambda: d.sphere(2 + size),
>     "a size that is text": lambda: d.sphere("10"),
>     "a size that is not a number": lambda: d.sphere(float("nan")),
>     "a size without end": lambda: d.sphere(float("inf")),
>     "a size that is yes or no": lambda: d.sphere(True),
>     "a reserved kind": lambda: d.node("revolve", inputs=(block,)),
>     "a kind that is a loop": lambda: d.node("repeat", inputs=(block,), numbers=(4,)),
>     "a turn about no axis": lambda: block.turn("w", 30),
>     "a root of another design": lambda: d.to_json(other.sphere(3)),
>     "a root that is no shape": lambda: d.to_json(1),
> }
> for what, call in mistakes.items():
>     try:
>         call()
>     except shapes.ShapeError as said:
>         assert str(said), what
>     else:
>         raise AssertionError(what + " was not refused")
> with tempfile.TemporaryDirectory() as folder:
>     path = Path(folder) / "never.shape.json"
>     try:
>         d.save(path, other.sphere(3))
>     except shapes.ShapeError:
>         pass
>     assert not path.exists(), "a file was written for a shape that was refused"
> # After all those refusals the design is what it was: one parameter and one box.
> assert text_of(d, block).count('"kind"') == 1
> print("[ measured ] %d mistakes, each refused with a message, and no file written" % len(mistakes))
>
> # --- every text Python wrote is a file of version 1 --------------------------------------------
> for text in written:
>     assert schema_check.check_text(text, schema) == [], schema_check.check_text(text, schema)
>     assert text.startswith('{\n  "schema_version": 1,\n') and text.endswith("}\n")
> print("[ measured ] %d texts written from Python: each valid against the schema" % len(written))
> print("ok")
> ```
<!-- context:end -->

## Connections
- [[Json]] - `imports` [EXTRACTED]
- [[Run by ctest python test_shapes.py testsdata. Shapes written in Python,…]] - `rationale_for` [EXTRACTED]
- [[__init__.py]] - `imports_from` [EXTRACTED]
- [[importlib_util]] - `imports` [EXTRACTED]
- [[module_at()]] - `contains` [EXTRACTED]
- [[numpy]] - `imports` [EXTRACTED]
- [[os]] - `imports` [EXTRACTED]
- [[pathlib]] - `imports_from` [EXTRACTED]
- [[rebuilt()]] - `contains` [EXTRACTED]
- [[same_answers()]] - `contains` [EXTRACTED]
- [[shapes.py]] - `imports_from` [EXTRACTED]
- [[subprocess]] - `imports` [EXTRACTED]
- [[sys]] - `imports` [EXTRACTED]
- [[tempfile]] - `imports` [EXTRACTED]
- [[text_of()_3]] - `contains` [EXTRACTED]
- [[whole()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293